import os
import string
import sys
from lxml import etree as etree_
#from . import autosar_config_api as supermod_config
#from . import autosar_all_api as supermod_all
#from . import utils4ParseARXML 
import autosar_config_api as supermod_config
import autosar_all_api as supermod_all
from lxml import etree
import uuid
import re as re_
import copy
from datetime import datetime
from watchdog.observers import Observer
from watchdog.events import FileSystemEventHandler
import time
import subprocess

Tag_pattern_ = re_.compile(r'({.*})?(.*)')

def parsexml_(infile, parser=None, **kwargs):
    if parser is None:
        # Use the lxml ElementTree compatible parser so that, e.g.,
        #   we ignore comments.
        parser = etree_.ETCompatXMLParser()
    try:
        if isinstance(infile, os.PathLike):
            infile = os.path.join(infile)
    except AttributeError:
        pass
    doc = etree_.parse(infile, parser=parser, **kwargs)
    return doc
def get_root_tag(node):
    tag = supermod_config.Tag_pattern_.match(node.tag).groups()[-1]
    rootClass = None
    rootClass = supermod_config.GDSClassesMapping.get(tag)
    if rootClass is None and hasattr(supermod_config, tag):
        rootClass = getattr(supermod_config, tag)
    return tag, rootClass

path2AR_Package={}
namespaces = {'ns': 'http://autosar_configuration.wumbuk'}
#如果path以“/”开头，则去掉
def defiltePath(path):
    if path[0]=='/':
        path=path[1:]
    return path

#创建包，同时更新path2AR_Package这个字典
def createPackageIter(rootNode,rootNodePath,pathList):
    global path2AR_Package
    if len(pathList)==0:
        return
    else:
        path=pathList[0]
        pathList.pop(0)
        path=rootNodePath+path
        if path not in path2AR_Package:
            AR_PACKAGES=rootNode.get_AR_PACKAGES()
            if AR_PACKAGES is None:
                AR_PACKAGES=supermod_all.AR_PACKAGESType.factory()
                rootNode.set_AR_PACKAGES(AR_PACKAGES)

            AR_PACKAGE=supermod_all.AR_PACKAGE.factory()
            shortName=supermod_all.IDENTIFIER.factory()
            shortName.set_valueOf_(path.split("/")[-1])
            AR_PACKAGE.set_SHORT_NAME(shortName)
            AR_PACKAGES.add_AR_PACKAGE(AR_PACKAGE)
            path2AR_Package[path]=AR_PACKAGE
            createPackageIter(AR_PACKAGE,path+"/",pathList)
        else:
            createPackageIter(path2AR_Package[path],path+"/",pathList)


#先初始化path2AR_Package
def init_path2AR_Package(rootNode):
    #每次调用，手动将path2AR_Package中的值置空
    global path2AR_Package
    path2AR_Package={}
    packageList=[]
    #packageList.append("/DataTypes/SwBaseTypes")
    packageList.append("/Timing")
    senderReceiverInterfaces=rootNode.xpath('//ns:Sender-Receiver-Interface',namespaces=namespaces)
    for senderReceiverInterface in senderReceiverInterfaces:
        temp=senderReceiverInterface.attrib["PACKAGE"]
        if temp not in packageList:
            packageList.append(temp)
    swAddrMethodPrototypes=rootNode.xpath('//ns:SwAddrMethod-Prototype',namespaces=namespaces)
    for swAddrMethodPrototype in swAddrMethodPrototypes:
        temp=swAddrMethodPrototype.attrib["PACKAGE"]
        if temp not in packageList:
            packageList.append(temp)
    packagePaths=rootNode.xpath('//ns:Package-Paths',namespaces=namespaces)
    for packagePath in packagePaths:
        temp=packagePath.attrib["INTERFACE-PACKAGE"]
        if temp not in packageList:
            packageList.append(temp)
        temp=packagePath.attrib["DATATYPE-PACKAGE"]
        if temp not in packageList:
            packageList.append(temp)
    additionalPackages=rootNode.xpath('//ns:Additional-Packages',namespaces=namespaces)
    for additionalPackage in additionalPackages:
        temp=additionalPackage.attrib["SWBASETYPE-PACKAGE"]
        if temp not in packageList:
            packageList.append(temp)
        temp=additionalPackage.attrib["CONSTANT-SPECIFICATION-PACKAGE"]
        if temp not in packageList:
            packageList.append(temp)
    componentXMLOptions=rootNode.xpath('//ns:Component-XML-Options',namespaces=namespaces)
    for componentXMLOption in componentXMLOptions:
        temp=componentXMLOption.attrib["Package"]
        if temp not in packageList:
            packageList.append(temp)
        temp=componentXMLOption.attrib["Implementation-Qualified-Name"]
        temp="/".join(temp.split("/"))
        if temp not in packageList:
            packageList.append(temp)
        internal_behavior=componentXMLOption.attrib["Internal-Behavior-Qualified-Name"]
        temp=internal_behavior
        if len(temp.split("/"))>2:
            temp="/".join(temp.split("/")[:-2])
        if temp not in packageList:
            packageList.append(temp)
    AUTOSAR=supermod_all.AUTOSAR.factory()
    path2AR_Package["/"]=AUTOSAR
    for packagePath in packageList:
        pathSplit=defiltePath(packagePath).split("/")
        createPackageIter(AUTOSAR,"/",pathSplit)
    if len(internal_behavior.split("/"))>2:
        application_name=internal_behavior.split("/")[-2]
        internal_name=internal_behavior.split("/")[-1]
        ar_package_internal=path2AR_Package["/".join(internal_behavior.split("/")[:-2])]
        if ar_package_internal.get_ELEMENTS() is None:
            ar_package_internal.set_ELEMENTS(supermod_all.ELEMENTSType.factory())
        application_sw_component_all=supermod_all.APPLICATION_SW_COMPONENT_TYPE.factory()
        application_sw_component_all.set_UUID(str(uuid.uuid4()))
        ar_package_internal.get_ELEMENTS().add_APPLICATION_SW_COMPONENT_TYPE(application_sw_component_all)
        path2AR_Package["/".join(internal_behavior.split("/")[:-1])]=application_sw_component_all
        short_name_all=supermod_all.IDENTIFIER.factory()    
        short_name_all.set_valueOf_(application_name)
        application_sw_component_all.set_SHORT_NAME(short_name_all)

id2NodeMap={}
id_name_maps_config={

}
name_id_maps_config={

}
#初始化本地配置文件中的id_name的映射关系，source为传入的文件
#初始化两个字典，一个是id_name_maps_config，另一个是name_id_maps_config
#还有一个是 id2NodeMap
def init_id_name_mappings(node,parent=""):
    attrs=node.attrib
    ID=attrs.get("ID")
    NAME=attrs.get("NAME")
    if ID and NAME:
        id_name_maps_config[ID]=NAME
        name_id_maps_config[NAME+parent]=ID
        id2NodeMap[ID]=node
    UUID=attrs.get("UUID")
    if UUID:
        id2NodeMap[UUID]=node
    if node.tag=="{http://autosar_configuration.wumbuk}Sender-Receiver-Interface":
        parent=parent+NAME
    for child in node:
        init_id_name_mappings(child,parent)
    if node.text=="{http://autosar_configuration.wumbuk}Sender-Receiver-Interface":
        parent=parent[:-len(NAME)]


def validateModel(configPath):
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    init_path2AR_Package(source)
    init_id_name_mappings(source)
    res=[]
    codeMappings=source.xpath("//ns:CODE-Mapping",namespaces=namespaces)
    for codeMapping in codeMappings:
        codeMappingsConfig=supermod_config.CODE_Mapping_Type().factory()
        codeMappingsConfig.build(codeMapping)
        functionsConfig=codeMappingsConfig.get_Functions()
        inportsConfig=codeMappingsConfig.get_Inports()
        outportsConfig=codeMappingsConfig.get_Outports()
        dataTransfersConfig=codeMappingsConfig.get_Data_Transfers()
        for functionPrototype in functionsConfig.get_Function_Prototype():
            runnable_entity_ref_id=functionPrototype.get_RUNNABLE_ENTITY_REF_ID()
            runnable_entity_ref_id=runnable_entity_ref_id.strip()
            if len(runnable_entity_ref_id)==0 or runnable_entity_ref_id not in id_name_maps_config.keys():
                name_function=functionPrototype.get_Source()
                temp="Function "+name_function+" is not mapped to an AUTOSAR RunnableEntity"
                res.append[temp]
        
        for inportPrototype in inportsConfig.get_Inport_Prototype():
            receive_port_ref_id=inportPrototype.get_RECEIVE_PORT_REF_ID()
            receive_port_ref_id=receive_port_ref_id.strip()
            element_ref_id=inportPrototype.get_ELEMENT_REF_ID()
            element_ref_id=element_ref_id.strip()
            if len(receive_port_ref_id)==0 or receive_port_ref_id not in id_name_maps_config.keys():
                name_inport_prototype=inportPrototype.get_Source()
                temp="Inport "+name_inport_prototype+" is not mapped to an AUTOSAR Port"
                res.append(temp)
            elif len(element_ref_id)==0 or element_ref_id not in id_name_maps_config.keys():
                name_inport_prototype=inportPrototype.get_Source()
                temp="Inport "+name_inport_prototype+" is not mapped to an AUTOSAR Port Element"
                res.append(temp)

        for outportPrototype in outportsConfig.get_Outport_Prototype():
            sender_port_ref_id=outportPrototype.get_SENDER_PORT_REF_ID()
            sender_port_ref_id=sender_port_ref_id.strip()
            element_ref_id=outportPrototype.get_ELEMENT_REF_ID()
            element_ref_id=element_ref_id.strip()
            if len(sender_port_ref_id)==0 or sender_port_ref_id not in id_name_maps_config.keys():
                name_outport_prototype=outportPrototype.get_Source()
                temp="Outport "+name_outport_prototype+" is not mapped to an AUTOSAR Port"
                res.append(temp)
            elif len(element_ref_id)==0 or element_ref_id not in id_name_maps_config.keys():
                name_outport_prototype=outportPrototype.get_Source()
                temp="Outport "+name_outport_prototype+" is not mapped to an AUTOSAR Port Element"
                res.append(temp)
        for dataTransferPrototype in dataTransfersConfig.get_Data_Transfer_Prototype():
            irv_ref_id=dataTransferPrototype.get_IRV_REF_ID()
            irv_ref_id=irv_ref_id.strip()
            if len(irv_ref_id)==0 or irv_ref_id not in id_name_maps_config.keys():
                name_data_transfer_prototype=dataTransferPrototype.get_Source()
                temp="Data Transfer "+name_data_transfer_prototype+" is not mapped to an AUTOSAR irv"
                res.append(temp)

    if len(res)==0:
        res.append("All mappings elements pass successfully")
    return res


def deleteUnmappedComponents(configPath):
    parser_config=None
    doc_config=parsexml_(configPath,parser_config)
    rootNode_config=doc_config.getroot()
    rootTag_config,rootClass_config=get_root_tag(rootNode_config)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(rootNode_config)
    autosarDictioanriesConfig=rootObj_config.get_AUTOSAR_Dictionary()
    codeMappingsConfig=rootObj_config.get_CODE_Mapping()
    id_autosarDictionary_set=set()
    codeMappingList=[]
    for autosarDictioanry in autosarDictioanriesConfig:
        ID=autosarDictioanry.get_ID()
        id_autosarDictionary_set.add(ID)
    for codeMapping in codeMappingsConfig:
        ID_codeMapping=codeMapping.get_ID()
        ID_codeMapping=ID_codeMapping.strip()
        autosar_Dictionary_REF_ID=codeMapping.get_AUTOSAR_DICTIONARY_REF_ID()
        autosar_Dictionary_REF_ID=autosar_Dictionary_REF_ID.strip()
        if len(ID_codeMapping)==0 or autosar_Dictionary_REF_ID not in id_autosarDictionary_set:
            pass
        else:
            codeMappingList.append(codeMapping)

    rootObj_config.set_CODE_Mapping(codeMappingList)
    f=open(configPath,'w',encoding='utf-8')
    sys.stdout=f
    sys.stdout.write('''<?xml version="1.0" encoding="UTF-8"?>
<!--
wumbuk自定义AUTOSAR配置元素信息，包含
1. AUTOSAR 定义信息
2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
-->''')
    #接下来把本地配置文件打印输入就行rootObj_config
    rootObj_config.export(
        sys.stdout,0,name_=rootTag_config,
        namespacedef_='',
        pretty_print=True,
        )
    f.close()
    return True

#给get()方法间接用
path2Node={}
internalBehavoirQualifiedName=""
def initInternalBehaviorQualifiedName(node):
    global internalBehavoirQualifiedName
    componentXMLOptions=node.xpath("//ns:Component-XML-Options",namespaces=namespaces)
    internalBehavoirQualifiedName = componentXMLOptions[0].attrib.get("Internal-Behavior-Qualified-Name")

def initPathNodeInfo(node,parent=[]):
    attrs=node.attrib
    NAME=attrs.get("NAME")
    if NAME:
        if NAME in path2Node.keys():
            path2Node[NAME].add(node)
        else:
            path2Node[NAME]=set()
            path2Node[NAME].add(node)
    if node.tag=="{http://autosar_configuration.wumbuk}Runnable-Entity":
        fullName=internalBehavoirQualifiedName+"/"+NAME
        if fullName:
            if fullName in path2Node.keys():
                path2Node[fullName].add(node)
            else:
                path2Node[fullName]=set()
                path2Node[fullName].add(node)        
    for child in node:
        initPathNodeInfo(child,parent) 


def get(configPath,elementPath,property):
    global path2Node
    path2Node={}
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    initInternalBehaviorQualifiedName(source)
    initPathNodeInfo(source)
    if elementPath=="XmlOptions":
        componentXMLOptions=source.xpath("//ns:SwcComponent",namespaces=namespaces)
        if property=="ComponentQualifiedName":
            return componentXMLOptions[0].attrib.get("NAME")
    flag=False
    res=[]
    if elementPath in path2Node.keys():
        nodes=path2Node[elementPath]
        for node in nodes:
            if property=="IsService":
                isService=node.attrib.get("IS-SERVICE")
                if isService:
                    return isService
                    
            elif property=="symbol":
                symbols=node.xpath(".//ns:Symbol",namespaces=namespaces)
                if len(symbols)>0:
                    return symbols[0].text
                    
            elif property=="DataElements":
                variable_data_prototypes=node.xpath(".//ns:Variable-Data-Prototype",namespaces=namespaces)
                for variable_data_prototype in variable_data_prototypes:
                    name_elment=variable_data_prototype.attrib.get("NAME")
                    res_temp=elementPath+"/"+name_elment
                    res.append(res_temp)

    return res


def set_(configPath,elementPath,property,value):
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    initInternalBehaviorQualifiedName(source)
    initPathNodeInfo(source)
    if elementPath=="XmlOptions":
        componentXMLOptions=source.xpath("//ns:SwcComponent",namespaces=namespaces)
        if property=="ComponentQualifiedName":
            componentXMLOptions[0].set("NAME",value)
            return True

    res=False
    if elementPath in path2Node.keys():
        nodes=path2Node[elementPath]
        for node in nodes:
            if property=="IsService":
                isService=node.attrib.get("IS-SERVICE")
                if isService:
                    #print("value:",value)
                    if value:
                        value_xml="true"
                    else:
                        value_xml="false"
                    node.set("IS-SERVICE",value_xml)
                    res=True
            elif property=="symbol":
                symbols=node.xpath(".//ns:Symbol",namespaces=namespaces)
                if len(symbols)>0:
                    symbols[0].text=value
                    res=True
            if res:
                rootTag_config,rootClass_config=get_root_tag(source)
                if rootClass_config is None:
                    rootTag_config='AUTOSAR_Type'
                    rootClass_config=supermod_config.AUTOSAR_Type
                rootObj_config=rootClass_config.factory()
                rootObj_config.build(source)
                original_stdout = sys.stdout  # Save the original sys.stdout
                try:
                    with open(configPath, 'w', encoding='utf-8') as f:
                        sys.stdout = f  # Redirect stdout to the file
                        print('''<?xml version="1.0" encoding="UTF-8"?>
                        <!--
                        wumbuk自定义AUTOSAR配置元素信息，包含
                        1. AUTOSAR 定义信息
                        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
                        -->''')
                        print(etree.tostring(source, pretty_print=True).decode(),file=f)    
                finally:
                    sys.stdout = original_stdout  # Reset stdout back to the original
                break
    return res

def find(configPath,rootPath,category,property,valueProperty,pathType,valuePathType):

    res=[]
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    if category=="SenderReceiverInterface":
        senderReceiverInterfaces=source.xpath("//ns:Sender-Receiver-Interface",namespaces=namespaces)
        for senderReceiverInterface in senderReceiverInterfaces:
            
            package=senderReceiverInterface.attrib.get("PACKAGE")
            name=senderReceiverInterface.attrib.get("NAME")
            if valuePathType=="FullyQualified":
                res_temp=package+"/"+name
            else:
                res_temp=name
            if property=="":
                res.append(res_temp)
            elif property=="IsService":
                if valueProperty==False:
                    valueProperty_="false"
                else:
                    valueProperty_="true"
                isService_xml=senderReceiverInterface.attrib.get("IS-SERVICE")
                if isService_xml==valueProperty_:
                    res.append(res_temp)
    elif category=="SwAddrMethod":
        swAddrMethod_Prototypes=source.xpath("//ns:SwAddrMethod-Prototype",namespaces=namespaces)
        for swAddrMethod_Prototype in swAddrMethod_Prototypes:
            package=swAddrMethod_Prototype.attrib.get("PACKAGE")
            name=swAddrMethod_Prototype.attrib.get("NAME")
            if valuePathType=="FullyQualified":
                res_temp=package+"/"+name
            else:
                res_temp=name   
            if property=="":
                res.append(res_temp)
            elif property=="SectionType":
                section_type_xml=swAddrMethod_Prototype.attrib.get("SECTION-TYPE")
                if valueProperty=="Var":
                    if section_type_xml=="VAR":
                        res.append(res_temp)
                elif valueProperty=="Code":
                    if section_type_xml=="CODE":
                        res.append(res_temp)
    return res
        

def delete(configPath,elementPath):
    res=False
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    initInternalBehaviorQualifiedName(source)
    initPathNodeInfo(source)
    if elementPath in path2Node.keys():
        nodes=path2Node[elementPath]
        for node in nodes:
            node.getparent().remove(node)
            res=True
        rootTag_config,rootClass_config=get_root_tag(source)
        if rootClass_config is None:
            rootTag_config='AUTOSAR_Type'
            rootClass_config=supermod_config.AUTOSAR_Type
        rootObj_config=rootClass_config.factory()
        rootObj_config.build(source)
        original_stdout = sys.stdout  # Save the original sys.stdout
        with open(configPath, 'w', encoding='utf-8') as f:
            sys.stdout = f  # Redirect stdout to the file
            print('''<?xml version="1.0" encoding="UTF-8"?>
            <!--
            wumbuk自定义AUTOSAR配置元素信息，包含
            1. AUTOSAR 定义信息
            2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
            -->''')
            rootObj_config.export(
                sys.stdout, 0, name_=rootTag_config,
                namespacedef_='',
                pretty_print=True
            )    
        sys.stdout = original_stdout  # Reset stdout back to the original
    
    return res

def getDefaultTypeValue(source):
    package_Paths=source.xpath("//ns:Package-Paths",namespaces=namespaces)
    datatype_package=package_Paths[0].attrib.get("DATATYPE-PACKAGE")
    implementation_data_types=source.xpath("//ns:IMPLEMENTATION-DATA-TYPE",namespaces=namespaces)
    short_name=implementation_data_types[0].xpath("//ns:SHORT-NAME",namespaces=namespaces)[0].text
    return datatype_package+"/"+short_name

def add_(configPath,parentPath,property,name):
    global path2Node
    path2Node={}
    res=False
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    initInternalBehaviorQualifiedName(source)
    initPathNodeInfo(source)
    if parentPath in path2Node.keys():
        nodes=path2Node[parentPath]
        for node in nodes:
            if property=="DataElements":
                node_data_elements=node.xpath("//ns:Data-Elements",namespaces=namespaces)[0]
                # 创建根节点 Variable-Data-Prototype，并设定属性
                varialbleDataPrototype = etree.SubElement(node_data_elements,"Variable-Data-Prototype")  # 使用字典来设置属性名中包含特殊字符的情况
                varialbleDataPrototype.set("ID",str(uuid.uuid4()))
                varialbleDataPrototype.set("NAME",name)
                varialbleDataPrototype.set("DISPLAY-FORMAT","")
                # 创建并添加 Sw-Calibration-Access 子节点
                cal_access = etree.SubElement(varialbleDataPrototype, "Sw-Calibration-Access")
                cal_access.text = "ReadOnly"

                # 创建并添加 Sw-AddrMethod 子节点
                addr_method = etree.SubElement(varialbleDataPrototype, "Sw-AddrMethod")
                addr_method.text = "None"

                # 创建并添加 Type-Tref 子节点，设定属性
                type_tref = etree.SubElement(varialbleDataPrototype, "Type-Tref", DEST="IMPLEMENTATION-DATA-TYPE")
                type_tref.text = getDefaultTypeValue(source)
                
                res=True
        rootTag_config,rootClass_config=get_root_tag(source)
        if rootClass_config is None:
            rootTag_config='AUTOSAR_Type'
            rootClass_config=supermod_config.AUTOSAR_Type
        rootObj_config=rootClass_config.factory()
        rootObj_config.build(source)
        original_stdout = sys.stdout  # Save the original sys.stdout
        with open(configPath, 'w', encoding='utf-8') as f:
            sys.stdout = f  # Redirect stdout to the file
            print('''<?xml version="1.0" encoding="UTF-8"?>
            <!--
            wumbuk自定义AUTOSAR配置元素信息，包含
            1. AUTOSAR 定义信息
            2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
            -->''')
            rootObj_config.export(
                sys.stdout, 0, name_=rootTag_config,
                namespacedef_='',
                pretty_print=True
            )    
        sys.stdout = original_stdout  # Reset stdout back to the original
    return res

def addPackageableElement(configPath,category,package,name,property,value):
    global path2Node
    path2Node={}
    res=False
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    if category=="SenderReceiverInterface":
        s_R_Interfaces_xml=source.xpath("//ns:S-R-Interfaces",namespaces=namespaces)[0]
        sender_receiver_interface=etree.SubElement(s_R_Interfaces_xml,"Sender-Receiver-Interface")
        sender_receiver_interface.set("ID",str(uuid.uuid4()))
        sender_receiver_interface.set("PACKAGE",package)
        sender_receiver_interface.set("NAME",name)
        if property=="IsService":
            if value==True:
                is_service_xml="true"
            else:
                is_service_xml="false"
            sender_receiver_interface.set("IS-SERVICE",is_service_xml)
        dataElements=etree.SubElement(sender_receiver_interface,"Data-Elements")
        res=True
    elif category=="SwAddrMethod":
        swAddrMethods_xml=source.xpath("//ns:SwAddrMethods",namespaces=namespaces)[0]
        swAddrMethodPrototype=etree.SubElement(swAddrMethods_xml,"SwAddrMethod-Prototype")
        swAddrMethodPrototype.set("ID",str(uuid.uuid4()))
        swAddrMethodPrototype.set("NAME",name)
        swAddrMethodPrototype.set("PACKAGE",package)
        swAddrMethodPrototype.set("EXPORT-XML-FILE","$ModelName_datatype.arxml")
        if property=="SectionType":
            if value=="Code":
                value_xml="CODE"
            elif value=="Var":
                value_xml="VAR"
            swAddrMethodPrototype.set("SECTION-TYPE",value_xml)
        res=True

    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        sys.stdout = f  # Redirect stdout to the file
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''')
        rootObj_config.export(
            sys.stdout, 0, name_=rootTag_config,
            namespacedef_='',
            pretty_print=True
        )    
    sys.stdout = original_stdout  # Reset stdout back to the original
    return res      

def getInternalDataPackaging(configPath):
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    code_mappings=source.xpath("//ns:CODE-Mapping",namespaces=namespaces) 
    code_mapping=code_mappings[0]
    return code_mapping.attrib.get("InternalDataPackaging")

def setInternalDataPackaging(configPath,value):
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    code_mappings=source.xpath("//ns:CODE-Mapping",namespaces=namespaces) 
    if len(code_mappings)>0:
        code_mapping=code_mappings[0]
        code_mapping.set("InternalDataPackaging",value)
        res=True
    else:
        res=False

    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        sys.stdout = f  # Redirect stdout to the file
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''')
        rootObj_config.export(
            sys.stdout, 0, name_=rootTag_config,
            namespacedef_='',
            pretty_print=True
        )    
    sys.stdout = original_stdout  # Reset stdout back to the original      
    return res


def setDataDefaults(configPath,elementCategory,property,value):
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    code_mappings=source.xpath("//ns:CODE-Mapping",namespaces=namespaces) 
    res=False
    if len(code_mappings)>0:
        if elementCategory=="InportsOutports" and property=="EndToEndProtectionMethod":
            code_mapping=code_mappings[0]
            code_mapping.attrib["dataDefaults"]=value
        
            res=True

    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''',file=f)
        print(etree.tostring(source, pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original      
    return res

def getDataDefaults(configPath,elementCategory,property):
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    code_mappings=source.xpath("//ns:CODE-Mapping",namespaces=namespaces) 
    code_mapping=code_mappings[0]
    if "dataDefaults" in code_mapping.attrib.keys():
        return code_mapping.attrib.get("dataDefaults")    
    else:
        return "ProtectionWrapper"

def getFunction(configPath,moEntryPointFunction):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    init_id_name_mappings(source)
    function_Prototypes_xml=source.xpath("//ns:Function-Prototype",namespaces=namespaces)
    for function_Prototype in function_Prototypes_xml:
        source_xml=function_Prototype.xpath(".//ns:Source",namespaces=namespaces)[0]
        if source_xml.text==moEntryPointFunction:
            id_ref_runnable=function_Prototype.attrib.get("RUNNABLE-ENTITY-REF-ID")
            runnable_name=id_name_maps_config[id_ref_runnable]
            if moEntryPointFunction=="DataDictionary":
                return runnable_name
            else:
                functionSwAddrMethod_xml=function_Prototype.xpath(".//ns:Function-SwAddrMethod",namespaces=namespaces)[0].text
                functionInternalDataSwAddrMethod_xml=function_Prototype.xpath(".//ns:Function-Internal-Data-SwAddrMethod",namespaces=namespaces)[0].text
                return runnable_name,functionSwAddrMethod_xml,functionInternalDataSwAddrMethod_xml

def getSwAddrMethodNames(source):

    res=[]
    swAddrMethodPrototypes=source.xpath("//ns:SwAddrMethod-Prototype",namespaces=namespaces)
    for swAddrMethodProtype in swAddrMethodPrototypes:
        name=swAddrMethodProtype.attrib.get("NAME")
        res.append(name)
    return res

def mapFunction(configPath,moEntryPointFunction,arRunnableEntity,swAddrMethod,swAddrMethod_name,swAddrMethodForInternalData,swAddrMethodForInternalData_name):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res=True
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    init_id_name_mappings(source)
    swAddrMethodNames=getSwAddrMethodNames(source)
    function_Prototypes_xml=source.xpath("//ns:Function-Prototype",namespaces=namespaces)
    for function_Prototype in function_Prototypes_xml:
        source_xml=function_Prototype.xpath(".//ns:Source",namespaces=namespaces)[0]
        if source_xml.text==moEntryPointFunction:    
            id_ref_runnableEntity=name_id_maps_config.get(arRunnableEntity,"")
            function_Prototype.set("RUNNABLE-ENTITY-REF-ID",id_ref_runnableEntity)
            if moEntryPointFunction=="DataDictionary":
                res=True
            else:
                if swAddrMethod=="SwAddrMethod":
                    if swAddrMethod_name in swAddrMethodNames:
                        function_SwAddrMethod=function_Prototype.xpath(".//ns:Function-SwAddrMethod",namespaces=namespaces)[0]
                        function_SwAddrMethod.text=swAddrMethod_name
                    else:
                        return swAddrMethod_name+" not a swAddrMethod Name!"
                if swAddrMethodForInternalData=="SwAddrMethodForInternalData":
                    if swAddrMethodForInternalData_name in swAddrMethodNames:
                        function_Internal_Data_SwAddrMethod=function_Prototype.xpath(".//ns:Function-Internal-Data-SwAddrMethod",namespaces=namespaces)[0]
                        function_Internal_Data_SwAddrMethod.text=swAddrMethodForInternalData_name
                    else:
                        return swAddrMethodForInternalData_name+" not a swAddrMethod Name!"

    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''',file=f)
        print(etree.tostring(source, pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original      
    return res

def getInport(configPath,moInport):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    init_id_name_mappings(source)
    inport_prototypes=source.xpath("//ns:Inport-Prototype",namespaces=namespaces)
    for inport_prototype in inport_prototypes:
        source_value=inport_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if source_value==moInport:
            receive_port_ref_id=inport_prototype.attrib.get("RECEIVE-PORT-REF-ID")
            element_ref_id=inport_prototype.attrib.get("ELEMENT-REF-ID")
            rportName=id_name_maps_config.get(receive_port_ref_id,"")
            elementName=id_name_maps_config.get(element_ref_id,"")
            dataAccessMode_value=inport_prototype.xpath(".//ns:DataAccessMode",namespaces=namespaces)[0].text
            return rportName,elementName,dataAccessMode_value
    return "","",""


def mapInport(configPath,moInport,arRPort,arElement,dataAccessMode):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res=True
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    init_id_name_mappings(source)
    inport_prototypes=source.xpath("//ns:Inport-Prototype",namespaces=namespaces)
    for inport_prototype in inport_prototypes:
        source_value=inport_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if source_value==moInport:
            receive_port_ref_id=name_id_maps_config.get(arRPort,"")
            interfaceRefId=id2NodeMap[receive_port_ref_id].attrib.get("INTERFACE-REF-ID")
            interfaceName=id_name_maps_config.get(interfaceRefId)
            element_ref_id=name_id_maps_config.get(arElement+interfaceName,"")
            inport_prototype.set("RECEIVE-PORT-REF-ID",receive_port_ref_id)
            inport_prototype.set("ELEMENT-REF-ID",element_ref_id)
            inport_prototype.xpath(".//ns:DataAccessMode",namespaces=namespaces)[0].text=dataAccessMode
            res=True
    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''',file=f)
        print(etree.tostring(source, pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original      
    return res
    
def getOutport(configPath,moOutport):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    init_id_name_mappings(source)
    inport_prototypes=source.xpath("//ns:Outport-Prototype",namespaces=namespaces)
    for inport_prototype in inport_prototypes:
        source_value=inport_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if source_value==moOutport:
            sender_port_ref_id=inport_prototype.attrib.get("SENDER-PORT-REF-ID")
            element_ref_id=inport_prototype.attrib.get("ELEMENT-REF-ID")
            pportName=id_name_maps_config.get(sender_port_ref_id,"")
            elementName=id_name_maps_config.get(element_ref_id,"")
            dataAccessMode_value=inport_prototype.xpath(".//ns:DataAccessMode",namespaces=namespaces)[0].text
            return pportName,elementName,dataAccessMode_value
    return "","",""


def mapOutport(configPath,moOutport,arPPort,arElement,dataAccessMode):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res=False
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    init_id_name_mappings(source)
    inport_prototypes=source.xpath("//ns:Outport-Prototype",namespaces=namespaces)
    for inport_prototype in inport_prototypes:
        source_value=inport_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if source_value==moOutport:
            sender_port_ref_id=name_id_maps_config.get(arPPort,"")
            interfaceRefId=id2NodeMap[sender_port_ref_id].attrib.get("INTERFACE-REF-ID")
            interfaceName=id_name_maps_config.get(interfaceRefId)
            element_ref_id=name_id_maps_config.get(arElement+interfaceName,"")
            inport_prototype.set("SENDER-PORT-REF-ID",sender_port_ref_id)
            inport_prototype.set("ELEMENT-REF-ID",element_ref_id)
            inport_prototype.xpath(".//ns:DataAccessMode",namespaces=namespaces)[0].text=dataAccessMode
            res=True
    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''',file=f)
        print(etree.tostring(source, pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original      
    return res

def getDataTransfer(configPath,moIrv):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    init_id_name_mappings(source)
    data_transfer_prototypes=source.xpath("//ns:Data-Transfer-Prototype",namespaces=namespaces)
    for data_transfer_prototype in data_transfer_prototypes:
        source_value=data_transfer_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if source_value==moIrv:
            irv_ref_id=data_transfer_prototype.attrib.get("IRV-REF-ID")
            irv_name=id_name_maps_config.get(irv_ref_id,"")
            irvAccessMode_value=data_transfer_prototype.xpath(".//ns:IrvAccessMode",namespaces=namespaces)[0].text
            return irv_name,irvAccessMode_value
    return "",""

def setDataTransfer(configPath,moIrv,arIrv,irvAccessMode):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res=False
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    init_id_name_mappings(source)
    data_transfer_prototypes=source.xpath("//ns:Data-Transfer-Prototype",namespaces=namespaces)
    for data_transfer_prototype in data_transfer_prototypes:
        source_value=data_transfer_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if source_value==moIrv:
            irv_ref_id=name_id_maps_config.get(arIrv,"")
            data_transfer_prototype.set("IRV-REF-ID",irv_ref_id)
            data_transfer_prototype.xpath(".//ns:IrvAccessMode",namespaces=namespaces)[0].text=irvAccessMode
            res=True
    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''',file=f)
        print(etree.tostring(source, pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original      
    return res

def mapState(configPath,moStateOwnerBlock,moState,arVarType,name,value):
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    state_prototypes=source.xpath("//ns:State-Prototype",namespaces=namespaces) 
    res=False
    for state_prototype in state_prototypes:
        path_value=state_prototype.xpath(".//ns:Path",namespaces=namespaces)[0].text
        source_value=state_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if path_value==moStateOwnerBlock and source_value==moState:
            state_prototype.xpath(".//ns:Mapped-To",namespaces=namespaces)[0].text=arVarType
            if name=="SwCalibrationAccess":
                sw_Calibration_Access=etree.SubElement(state_prototype,"Sw-Calibration-Access")
                sw_Calibration_Access.text=value
                res=True

    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''',file=f)
        print(etree.tostring(source, pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original      
    return res

def getState(configPath,moStateOwnerBlock,moState,arProperty):
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    state_prototypes=source.xpath("//ns:State-Prototype",namespaces=namespaces) 
    for state_prototype in state_prototypes:
        path_value=state_prototype.xpath(".//ns:Path",namespaces=namespaces)[0].text
        source_value=state_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if path_value==moStateOwnerBlock and source_value==moState:
            mapped_to=state_prototype.xpath(".//ns:Mapped-To",namespaces=namespaces)[0].text
            if arProperty=="SwCalibrationAccess":
                sw_Calibration_Access_list=state_prototype.xpath(".//ns:Sw-Calibration-Access",namespaces=namespaces)
                if len(sw_Calibration_Access_list)>0:
                    return sw_Calibration_Access_list[0].text
                else:
                    return "ReadOnly"
            else:
                return mapped_to
    return res  

def mapParameter(configPath,moParameter,arParamType,Name,Value):
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    model_parameter_prototypes=source.xpath("//ns:Model-Parameter-Prototype",namespaces=namespaces) 
    res=False
    for model_parameter_prototype in model_parameter_prototypes:
        source_value=model_parameter_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if source_value.strip()==moParameter:
            model_parameter_prototype.xpath(".//ns:Mapped-To",namespaces=namespaces)[0].text=arParamType
            if Name=="":
                res=True
            elif Name=="SwCalibrationAccess":
                 model_parameter_prototype.xpath(".//ns:Sw-Calibration-Access",namespaces=namespaces)[0].text=Value
                 res=True
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''',file=f)
        print(etree.tostring(source, pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original      
    return res

def getParameter(configPath,moParameter,arProperty):
    res=""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    model_parameter_prototypes=source.xpath("//ns:Model-Parameter-Prototype",namespaces=namespaces)  
    for model_parameter_prototype in model_parameter_prototypes:
        source_value=model_parameter_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if source_value.strip()==moParameter:
            mapped_to=model_parameter_prototype.xpath(".//ns:Mapped-To",namespaces=namespaces)[0].text
            if arProperty=="SwCalibrationAccess":
                sw_Calibration_Access_list=model_parameter_prototype.xpath(".//ns:Sw-Calibration-Access",namespaces=namespaces)
                if len(sw_Calibration_Access_list)>0:
                    return sw_Calibration_Access_list[0].text
                else:
                    return "ReadOnly"
            else:
                return mapped_to
    return res  

def addSignal(configPath,outPortPath):
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    signals=source.xpath("//ns:Signals",namespaces=namespaces)
    res=False
    if len(signals)>0:
        signals_xml=signals[0]
    else:
        signals_state=source.xpath("//ns:Signals-States",namespaces=namespaces)[0]
        signals_xml=etree.SubElement(signals_state,"Signals")
    source_val=outPortPath.split("/")[-1]
    mapped_to_val="None"
    path_val=".".join(outPortPath.split("/")[:-1])
    sw_calibation_access_val="ReadOnly"
    signal_prototypes=signals_xml.xpath(".//ns:Signal-Prototype",namespaces=namespaces)
    for signal_prototype in signal_prototypes:
        source_=signal_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        path_=signal_prototype.xpath(".//ns:Path",namespaces=namespaces)[0].text
        if source_==source_val and path_==path_val:
            return False
    signal_protoype_xml=etree.SubElement(signals_xml,"Signal-Prototype")
    signal_protoype_xml.set("ID",str(uuid.uuid4()))
    source_xml=etree.SubElement(signal_protoype_xml,"Source")
    source_xml.text=source_val
    mapped_to_xml=etree.SubElement(signal_protoype_xml,"Mapped-To")
    mapped_to_xml.text=mapped_to_val
    path_xml=etree.SubElement(signal_protoype_xml,"Path")
    path_xml.text=path_val
    swCalibrationAccess_xml=etree.SubElement(signal_protoype_xml,"Sw-Calibration-Access")
    swCalibrationAccess_xml.text=sw_calibation_access_val
    res=True

    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        sys.stdout = f  # Redirect stdout to the file
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''')
        print(etree.tostring(source,pretty_print=True).decode(),file=f) 
    sys.stdout = original_stdout  # Reset stdout back to the original   

    return res

def removeSignal(configPath,outPortPath):
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()
    signals=source.xpath("//ns:Signals",namespaces=namespaces)
    res=False
    if len(signals)>0:
        signals_xml=signals[0]
    else:
        signals_state=source.xpath("//ns:Signals-States",namespaces=namespaces)[0]
        signals_xml=etree.SubElement(signals_state,"Signals")
    source_val=outPortPath.split("/")[-1]
    mapped_to_val="None"
    path_val=".".join(outPortPath.split("/")[:-1])
    sw_calibation_access_val="ReadOnly"
    signal_prototypes=signals_xml.xpath(".//ns:Signal-Prototype",namespaces=namespaces)

    for signal_prototype in signal_prototypes:
        source_=signal_prototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        path_=signal_prototype.xpath(".//ns:Path",namespaces=namespaces)[0].text
        if source_==source_val and path_==path_val:
            signals_xml.remove(signal_prototype)
            res=True

    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        sys.stdout = f  # Redirect stdout to the file
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''')
        print(etree.tostring(source,pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original   

    return res   

    
def getSignal(configPath,outPortPath,arProperty):
    res=""
    parser=None
    source_val=outPortPath.split("/")[-1]
    path_val=".".join(outPortPath.split("/")[:-1])
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    signalPrototypes=source.xpath("//ns:Signal-Prototype",namespaces=namespaces) 
    for signalPrototype in signalPrototypes:
        path_value=signalPrototype.xpath(".//ns:Path",namespaces=namespaces)[0].text
        source_value=signalPrototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if path_value==path_val and source_value==source_val:
            if arProperty=="":
                mapped_to=signalPrototype.xpath(".//ns:Mapped-To",namespaces=namespaces)[0].text
                return mapped_to
            elif arProperty=="SwCalibrationAccess":
                sw_Calibration_Access_list=signalPrototype.xpath(".//ns:Sw-Calibration-Access",namespaces=namespaces)
                if len(sw_Calibration_Access_list)>0:
                    return sw_Calibration_Access_list[0].text
                else:
                    return "ReadOnly"
    return res  

def mapSignal(configPath,outPortPath,arVarType,Name,Value):
    res=False
    parser=None
    source_val=outPortPath.split("/")[-1]
    path_val=".".join(outPortPath.split("/")[:-1])
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    signalPrototypes=source.xpath("//ns:Signal-Prototype",namespaces=namespaces) 
    for signalPrototype in signalPrototypes:
        path_value=signalPrototype.xpath(".//ns:Path",namespaces=namespaces)[0].text
        source_value=signalPrototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        mapped_to=signalPrototype.xpath(".//ns:Mapped-To",namespaces=namespaces)[0]
        if path_value==path_val and source_value==source_val:    
            mapped_to.text=arVarType
            if Name=="":
                res=True
            else:
                swCalibrationAccess=signalPrototype.xpath(".//ns:Sw-Calibration-Access",namespaces=namespaces)[0]
                swCalibrationAccess.text=Value
                res=True
    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        sys.stdout = f  # Redirect stdout to the file
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''',file=f)
        print(etree.tostring(source,pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original  
    return res

def getDataStore(configPath,moDataStorePath,arProperty):
    res=""
    parser=None
    source_val=moDataStorePath.split("/")[-1]
    path_val=".".join(moDataStorePath.split("/")[:-1])
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    dataStorePrototypes=source.xpath("//ns:Data-Store-Prototype",namespaces=namespaces) 
    for dataStorePrototype in dataStorePrototypes:
        path_value=dataStorePrototype.xpath(".//ns:Path",namespaces=namespaces)[0].text
        source_value=dataStorePrototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if path_value==path_val and source_value==source_val:
            if arProperty=="":
                mapped_to=dataStorePrototype.xpath(".//ns:Mapped-To",namespaces=namespaces)[0].text
                return mapped_to
            elif arProperty=="NeedsNVRAMAccess":
                needsNVRAMAccessList=dataStorePrototype.xpath(".//ns:NeedsNVRAMAccess",namespaces=namespaces)
                if len(needsNVRAMAccessList)>0:
                    return needsNVRAMAccessList[0].text
                else:
                    return "false"
    return res

def mapDataStore(configPath,moDataStorePath,arVarType,Name,Value):
    res=""
    parser=None
    source_val=moDataStorePath.split("/")[-1]
    path_val=".".join(moDataStorePath.split("/")[:-1])
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    dataStorePrototypes=source.xpath("//ns:Data-Store-Prototype",namespaces=namespaces) 
    for dataStorePrototype in dataStorePrototypes:
        path_value=dataStorePrototype.xpath(".//ns:Path",namespaces=namespaces)[0].text
        source_value=dataStorePrototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        mapped_to=dataStorePrototype.xpath(".//ns:Mapped-To",namespaces=namespaces)[0]
        if path_value==path_val and source_value==source_val:    
            mapped_to.text=arVarType
            if Name=="":
                res=True
            else:
                needsNVRAMAccess=dataStorePrototype.xpath(".//ns:NeedsNVRAMAccess",namespaces=namespaces)[0]
                needsNVRAMAccess.text=Value
                res=True
    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        sys.stdout = f  # Redirect stdout to the file
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''')
        print(etree.tostring(source, pretty_print=True).decode(),file=f) 
    sys.stdout = original_stdout  # Reset stdout back to the original  
    return res      


def getFunctionCaller(configPath,moFcnName):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res="",""
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    init_id_name_mappings(source)
    functionCallerPrototypes=source.xpath("//ns:Function-Caller-Prototype",namespaces=namespaces) 
    for functionCallerPrototype in functionCallerPrototypes:
        source_value=functionCallerPrototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if moFcnName==source_value: 
            client_port_ref_id=functionCallerPrototype.attrib.get("CLIENT-PORT-REF-ID")
            operation_ref_id=functionCallerPrototype.attrib.get("OPERATION-REF-ID")
            arPortName=id_name_maps_config.get(client_port_ref_id,"")
            arOperationName=id_name_maps_config.get(operation_ref_id,"")
            return arPortName,arOperationName
    return "",""

def mapFunctionCaller(configPath,moFcnName,arPortName,arOperationName):
    global id_name_maps_config,name_id_maps_config
    id_name_maps_config={}
    name_id_maps_config={}
    res=False
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    init_id_name_mappings(source)
    functionCallerPrototypes=source.xpath("//ns:Function-Caller-Prototype",namespaces=namespaces) 
    for functionCallerPrototype in functionCallerPrototypes:
        source_value=functionCallerPrototype.xpath(".//ns:Source",namespaces=namespaces)[0].text
        if moFcnName==source_value: 
            client_port_ref_id=name_id_maps_config.get(arPortName,"")
            operation_ref_id=name_id_maps_config.get(arOperationName,"")
            functionCallerPrototype.set("CLIENT-PORT-REF-ID",client_port_ref_id)
            functionCallerPrototype.set("OPERATION-REF-ID",operation_ref_id)
            res=True
    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        sys.stdout = f  # Redirect stdout to the file
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''')
        print(etree.tostring(source, pretty_print=True).decode(),file=f)
    sys.stdout = original_stdout  # Reset stdout back to the original  
    return res 

def api_delete(configPath):
    global id_name_maps_config,name_id_maps_config,id2NodeMap
    id_name_maps_config={}
    name_id_maps_config={}
    id2NodeMap={}
    res=False
    parser=None
    doc=parsexml_(configPath,parser)
    source=doc.getroot()   
    init_id_name_mappings(source)
    autosar_Dictionary_list=source.xpath("//ns:AUTOSAR-Dictionary",namespaces=namespaces) 
    for autosar_Dictionary in autosar_Dictionary_list:
        model_name_xml=autosar_Dictionary.attrib.get("MODEL-NAME","")
        if model_name_xml==configPath[:-len("_configuration.xml")]:
            id_autosar_dictionary=autosar_Dictionary.attrib.get("ID","")
            autosar_node=source.xpath("//ns:AUTOSAR",namespaces=namespaces)[0]
            autosar_node.remove(autosar_Dictionary)
            res=True
    code_mapping_list=source.xpath("//ns:CODE-Mapping",namespaces=namespaces)
    for code_mapping in code_mapping_list:
        autosar_dictionary_ref_id=code_mapping.attrib.get("AUTOSAR-DICTIONARY-REF-ID")
        if autosar_dictionary_ref_id==id_autosar_dictionary:
            autosar_node.remove(code_mapping)
            res=True
    rootTag_config,rootClass_config=get_root_tag(source)
    if rootClass_config is None:
        rootTag_config='AUTOSAR_Type'
        rootClass_config=supermod_config.AUTOSAR_Type
    rootObj_config=rootClass_config.factory()
    rootObj_config.build(source)
    original_stdout = sys.stdout  # Save the original sys.stdout
    with open(configPath, 'w', encoding='utf-8') as f:
        sys.stdout = f  # Redirect stdout to the file
        print('''<?xml version="1.0" encoding="UTF-8"?>
        <!--
        wumbuk自定义AUTOSAR配置元素信息，包含
        1. AUTOSAR 定义信息
        2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
        -->''')
        #rootObj_config.export(
        #    sys.stdout, 0, name_=rootTag_config,
        #    namespacedef_='',
        #    pretty_print=True
        #)
        print(etree.tostring(source, pretty_print=True).decode(),file=f)    
    sys.stdout = original_stdout  # Reset stdout back to the original  
    return res     


def getRPortAndElement(source):
    res=[]
    receiverPort_Prototypes=source.xpath(".//ns:ReceiverPort-Prototype",namespaces=namespaces)
    for receiverPort_Prototype in receiverPort_Prototypes:
        id_receiverPort=receiverPort_Prototype.attrib.get("ID")
        nonqueued_receiver_com_specs=receiverPort_Prototype.xpath(".//ns:Nonqueued-Receiver-Com-Spec",namespaces=namespaces)
        for nonqueued_receiver_com_spec in nonqueued_receiver_com_specs:
            id_element=nonqueued_receiver_com_spec.attrib.get("ELEMENT-REF-ID")
            res.append((id_receiverPort,id_element))
    return res

def getPPortAndElement(source):
    res=[]
    senderPort_Prototypes=source.xpath(".//ns:SenderPort-Prototype",namespaces=namespaces)
    for senderPort_Prototype in senderPort_Prototypes:
        id_senderPort=senderPort_Prototype.attrib.get("ID")
        nonqueued_sender_com_specs=senderPort_Prototype.xpath(".//ns:Nonqueued-Sender-Com-Spec",namespaces=namespaces)
        for nonqueued_sender_com_spec in nonqueued_sender_com_specs:
            id_element=nonqueued_sender_com_spec.attrib.get("ELEMENT-REF-ID")
            res.append((id_senderPort,id_element))
    return res

def deleteRPortAndElements(rPortAndElements,source):
    id_rPort_set=set()
    id_element_set=set()
    for rPortAndElement in rPortAndElements:
        id_rPort,id_element=rPortAndElement[0],rPortAndElement[1]
        id_rPort_set.add(id_rPort)
        id_element_set.add(id_element)
    data_elements_list=source.xpath("//ns:Data-Elements",namespaces=namespaces)
    for data_elements in data_elements_list:
        variable_data_prototype_list=data_elements.xpath(".//ns:Variable-Data-Prototype",namespaces=namespaces)
        for variable_data_prototype in variable_data_prototype_list:
            id_data_element=variable_data_prototype.attrib.get("ID","")
            if id_data_element in id_element_set:
                variable_data_prototype.getparent().remove(variable_data_prototype)

    receiverPort_Specs_list=source.xpath("//ns:ReceiverPort-Specs",namespaces=namespaces)
    for receiverPort_Spces in receiverPort_Specs_list:
        nonqueued_receiver_com_spec_list=receiverPort_Spces.xpath(".//ns:Nonqueued-Receiver-Com-Spec",namespaces=namespaces)
        for nonqueued_receiver_com_spec in nonqueued_receiver_com_spec_list:
            id_element_ref=nonqueued_receiver_com_spec.attrib.get("ELEMENT-REF-ID","")
            if id_element_ref in id_element_set:
                nonqueued_receiver_com_spec.getparent().remove(nonqueued_receiver_com_spec)    

    return source

def deletePPortAndElements(pPortAndElements,source):
    id_pPort_set=set()
    id_element_set=set()
    for pPortAndElement in pPortAndElements:
        id_pPort,id_element=pPortAndElement[0],pPortAndElement[1]
        id_pPort_set.add(id_pPort)
        id_element_set.add(id_element)

    data_elements_list=source.xpath("//ns:Data-Elements",namespaces=namespaces)
    for data_elements in data_elements_list:
        variable_data_prototype_list=data_elements.xpath(".//ns:Variable-Data-Prototype",namespaces=namespaces)
        for variable_data_prototype in variable_data_prototype_list:
            id_data_element=variable_data_prototype.attrib.get("ID","")
            if id_data_element in id_element_set:
                variable_data_prototype.getparent().remove(variable_data_prototype)

    senderPort_Specs_list=source.xpath("//ns:SenderPort-Specs",namespaces=namespaces)
    for senderPort_Spces in senderPort_Specs_list:
        nonqueued_sender_com_spec_list=senderPort_Spces.xpath(".//ns:Nonqueued-Sender-Com-Spec",namespaces=namespaces)
        for nonqueued_sender_com_spec in nonqueued_sender_com_spec_list:
            id_element_ref=nonqueued_sender_com_spec.attrib.get("ELEMENT-REF-ID","")
            if id_element_ref in id_element_set:
                nonqueued_sender_com_spec.getparent().remove(nonqueued_sender_com_spec)    

    return source


file_created = False
def generateMoXmlTxt(exePath,moPath,path_observed):
        # 定义观察者和事件处理器类
    class MyHandler(FileSystemEventHandler):
        def __init__(self,process):
            super().__init__()
            self.process = process
        def check_last_line(self, filepath):
            with open(filepath, 'r') as file:
                lines = file.readlines()
                if lines and lines[-1].strip() == "</ModelicaInfo>":
                    return True
                else:
                    return False
        def on_created(self, event):
            global file_created
            if event.src_path.endswith("moInfo.xml"):
                #print("New equations.txt file created. Terminating Python program.")
                file_created = True
                while not self.check_last_line(event.src_path):
                    time.sleep(0.1)  # 每次循环等待0.1秒
                self.process.terminate()  # 终止外部进程
                
    # 假设你的C++可执行文件为 OMShell.exe
    executable_path = exePath
    # 传递给可执行文件的命令行参数
    argv = [moPath, path_observed+"/moInfo.xml"]  # 替换成你实际的命令行参数列表
    # 使用subprocess模块启动外部进程
    #process = subprocess.Popen([executable_path] + argv, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    process = subprocess.Popen([executable_path] + argv, stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True)
    # 启动观察者和事件处理器
    event_handler = MyHandler(process)
    observer = Observer()
    observer.schedule(event_handler, path=path_observed, recursive=False)
    observer.start()
    # 获取进程的输出和错误信息
    stdout, stderr = process.communicate()
    #print(stdout)
    #print(stderr)
    process.wait()  # 等待进程结束
    observer.stop()  # 停止观察者
    return file_created

def api_create(configPath,modelPath,mode="default",Name="",Value=""):
   # print("this is a test")
    #1.先调用cpp写的exe生成表达modelica信息的xml文本文件
    sysplorerBinPath=os.getenv("SysplorerBin")
    exePath=sysplorerBinPath+"/JuliaFunctions.exe"
    userName=os.getenv("USERNAME")
    path_observed=os.path.join('C:\\','Users',userName,'Documents','AR','temp')
    xmlTxtPath=os.path.join('C:\\','Users',userName,'Documents','AR','temp','moInfo.xml')
    if os.path.exists(xmlTxtPath):
        os.remove(xmlTxtPath)
    is_generate=generateMoXmlTxt(exePath,modelPath,path_observed)
   # print("is_generate:",is_generate)
    if is_generate:
        parser=None
        doc=parsexml_(configPath,parser)
        source=doc.getroot()

        parser_=None
        doc_=parsexml_(xmlTxtPath,parser_)
        source_mo=doc_.getroot()

        rPort_moList=source_mo.xpath(".//RPort")
        inports_configList=source.xpath("//ns:Inports",namespaces=namespaces)
        if not inports_configList:
            code_mapping_configList=source.xpath("//ns:CODE-Mapping",namespaces=namespaces)
            if not code_mapping_configList:
                code_mapping_config=etree.SubElement(source,"CODE-Mapping")
                code_mapping_config.set("ID",str(uuid.uuid4()))
            else:
                code_mapping_config=code_mapping_configList[0]
            inports_config=etree.SubElement(code_mapping_config,"Inports")
        else:
            inports_config=inports_configList[0]

        pPort_moList=source_mo.xpath(".//PPort")
        outports_configList=source.xpath("//ns:Outports",namespaces=namespaces)
        if not outports_configList:
            outports_config=etree.SubElement(code_mapping_config,"Outports")
        else:
            outports_config=outports_configList[0]

        if mode=="default":
            inports_config.clear()
            outports_config.clear()
            rPortAndElements=getRPortAndElement(source)
            pPortAndElements=getPPortAndElement(source)
            i_=0
            for i in range(len(rPort_moList)):
                inPort_mo=rPort_moList[i]
                if i_ <len(rPortAndElements):
                    id_rport,id_elment=rPortAndElements[i_]
                else:
                    id_rport,id_elment="",""
                inport_prototype_xml=etree.SubElement(inports_config,"Inport-Prototype")
                inport_prototype_xml.set("RECEIVE-PORT-REF-ID",id_rport)
                inport_prototype_xml.set("ELEMENT-REF-ID",id_elment)
                source_xml=etree.SubElement(inport_prototype_xml,"Source")
                source_xml.text=inPort_mo.attrib.get("name")
                dataAccessMode=etree.SubElement(inport_prototype_xml,"DataAccessMode")
                if "Error" in inPort_mo.attrib.get("name"):
                    dataAccessMode.text="ErrorStatus"
                else:
                    dataAccessMode.text="ImplicitReceive"
                    i_=i_+1

            for i,outPort_mo in enumerate(pPort_moList):
                if i <len(pPortAndElements):
                    id_pport,id_elment=pPortAndElements[i]
                else:
                    id_pport,id_elment="",""
                outport_prototype_xml=etree.SubElement(outports_config,"Outport-Prototype")
                outport_prototype_xml.set("SENDER-PORT-REF-ID",id_pport)
                outport_prototype_xml.set("ELEMENT-REF-ID",id_elment)
                source_xml=etree.SubElement(outport_prototype_xml,"Source")
                source_xml.text=outPort_mo.attrib.get("name")
                dataAccessMode=etree.SubElement(outport_prototype_xml,"DataAccessMode")
                if "Error" in outPort_mo.attrib.get("name"):
                    dataAccessMode.text="ErrorStatus"
                else:
                    dataAccessMode.text="ImplicitSend"          
        elif mode=="init":
            inports_config.clear()
            outports_config.clear()
            rPortAndElements=getRPortAndElement(source)
            pPortAndElements=getPPortAndElement(source)
            i_=0
            for i in range(len(rPort_moList)):
                inPort_mo=rPort_moList[i]
                if i_ <len(rPortAndElements):
                    id_rport,id_elment=rPortAndElements[i_]
                else:
                    id_rport,id_elment="",""
                inport_prototype_xml=etree.SubElement(inports_config,"Inport-Prototype")
                inport_prototype_xml.set("RECEIVE-PORT-REF-ID","")
                inport_prototype_xml.set("ELEMENT-REF-ID","")
                source_xml=etree.SubElement(inport_prototype_xml,"Source")
                source_xml.text=inPort_mo.attrib.get("name")
                dataAccessMode=etree.SubElement(inport_prototype_xml,"DataAccessMode")
                if "Error" in inPort_mo.attrib.get("name"):
                    dataAccessMode.text="ErrorStatus"
                else:
                    dataAccessMode.text="ImplicitReceive"
                    i_=i_+1

           
            for i,outPort_mo in enumerate(pPort_moList):
            
                if i <len(pPortAndElements):
                    id_pport,id_elment=pPortAndElements[i]
                else:
                    id_pport,id_elment="",""
                outport_prototype_xml=etree.SubElement(outports_config,"Outport-Prototype")
                outport_prototype_xml.set("SENDER-PORT-REF-ID","")
                outport_prototype_xml.set("ELEMENT-REF-ID","")
                source_xml=etree.SubElement(outport_prototype_xml,"Source")
                source_xml.text=outPort_mo.attrib.get("name")
                dataAccessMode=etree.SubElement(outport_prototype_xml,"DataAccessMode")
                if "Error" in outPort_mo.attrib.get("name"):
                    dataAccessMode.text="ErrorStatus"
                else:
                    dataAccessMode.text="ImplicitSend"             

        elif mode=="incremental":
            inports_config.clear()
            outports_config.clear()
            rPortAndElements=getRPortAndElement(source)
            pPortAndElements=getPPortAndElement(source)
            i_=0
            for i in range(len(rPort_moList)):
                inPort_mo=rPort_moList[i]
                if i_ <len(rPortAndElements):
                    id_rport,id_elment=rPortAndElements[i_]
                else:
                    id_rport,id_elment="",""
                inport_prototype_xml=etree.SubElement(inports_config,"Inport-Prototype")
                inport_prototype_xml.set("RECEIVE-PORT-REF-ID",id_rport)
                inport_prototype_xml.set("ELEMENT-REF-ID",id_elment)
                source_xml=etree.SubElement(inport_prototype_xml,"Source")
                source_xml.text=inPort_mo.attrib.get("name")
                dataAccessMode=etree.SubElement(inport_prototype_xml,"DataAccessMode")
                if "Error" in inPort_mo.attrib.get("name"):
                    dataAccessMode.text="ErrorStatus"
                else:
                    dataAccessMode.text="ImplicitReceive"
                    i_=i_+1

            for i,outPort_mo in enumerate(pPort_moList):
                if i <len(pPortAndElements):
                    id_pport,id_elment=pPortAndElements[i]
                else:
                    id_pport,id_elment="",""
                outport_prototype_xml=etree.SubElement(outports_config,"Outport-Prototype")
                outport_prototype_xml.set("SENDER-PORT-REF-ID",id_pport)
                outport_prototype_xml.set("ELEMENT-REF-ID",id_elment)
                source_xml=etree.SubElement(outport_prototype_xml,"Source")
                source_xml.text=outPort_mo.attrib.get("name")
                dataAccessMode=etree.SubElement(outport_prototype_xml,"DataAccessMode")
                if "Error" in outPort_mo.attrib.get("name"):
                    dataAccessMode.text="ErrorStatus"
                else:
                    dataAccessMode.text="ImplicitSend"  
            
            if len(rPortAndElements)>len(rPort_moList):
                source=deleteRPortAndElements(rPortAndElements[len(rPort_moList):],source)
            if len(pPortAndElements)>len(pPort_moList):
                source=deletePPortAndElements(pPortAndElements[len(pPort_moList):],source)

        else:
            return False

        rootTag_config,rootClass_config=get_root_tag(source)
        if rootClass_config is None:
            rootTag_config='AUTOSAR_Type'
            rootClass_config=supermod_config.AUTOSAR_Type
        rootObj_config=rootClass_config.factory()
        rootObj_config.build(source)
        original_stdout = sys.stdout  # Save the original sys.stdout
        with open(configPath, 'w', encoding='utf-8') as f:
            sys.stdout = f  # Redirect stdout to the file
            print('''<?xml version="1.0" encoding="UTF-8"?>
            <!--
            wumbuk自定义AUTOSAR配置元素信息，包含
            1. AUTOSAR 定义信息
            2. AUTOSAR 配置信息，即AUTOSAR的配置信息映射到哪部分的Modelica模型中
            -->''')
            print(etree.tostring(source, pretty_print=True).decode(),file=f)  
        sys.stdout = original_stdout  # Reset stdout back to the original         
        res=True
    else:
        res= False
    return res


def add_enum_definition(filename, enum_name, enum_values):
    with open(filename, 'r') as file:
        lines = file.readlines()

    # 寻找插入位置
    insertion_index = None
    for i, line in enumerate(lines):
        if 'package ' in line and line.strip().startswith('package'):
            insertion_index = i+1
            break

    if insertion_index is not None:
        # 构建枚举类型定义
        enum_definition = f'type {enum_name} = enumeration(\n'
        for i,value in enumerate(enum_values):
            if i<len(enum_values)-1:
                enum_definition += f'  {value},\n'
            else:
                enum_definition += f'  {value} \n'
        enum_definition += ');'

        # 在插入位置之前插入枚举类型定义
        lines.insert(insertion_index, enum_definition + '\n')

        # 将修改后的内容写回文件
        with open(filename, 'w') as file:
            file.writelines(lines)
       # print(f"枚举类型 '{enum_name}' 已成功添加到文件 '{filename}' 中。")
        return True
    else:
        return False
       # print("未找到适当的插入位置。")

def createEnumeration(moName,name="",compuMethodPath="",implementaitonDataTypePath="",applicationDataTypePath=""):
    enumvalue=[]
    if len(compuMethodPath)>0:
        enumvalue.append(compuMethodPath.split("/")[-1])
    if len(implementaitonDataTypePath)>0:
        enumvalue.append(implementaitonDataTypePath.split("/")[-1])
    if len(applicationDataTypePath)>0:
        enumvalue.append(applicationDataTypePath.split("/")[-1])
    return add_enum_definition(moName,name,enumvalue)



if __name__ == '__main__':
    #print("hello world")
    #createEnumeration("C:\\Users\\ASUS\\Desktop\\test\\M2\\Examples\\Swc_Expfcns_Example.mo","yph","this","is","test")
    #configuration_path="C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml"
    configuration_path="C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml"
    mapSignal(configuration_path,"M2/Examples/Swc_Expfcns_Example/RunnableEntity1_subsystem/subsystem_EnableSubsystem.y_","StaticMemeory","","")
    
    #modelPath="C:\\Users\\ASUS\\Desktop\\test\\M2\\Examples\\Swc_Expfcns_Example.mo"
    #api_create(configuration_path,modelPath,"incremental","","")
    #results=validateModel(configuration_path)
    #for result in results:
    #    print(result)
    #deleteUnmappedComponents("C:\\Users\\ASUS\\Documents\\MWORKS\\autosar_swc_configuration.xml")
    #res=get(configuration_path,"In1_1s","IsService")
    #res=get(configuration_path,'XmlOptions','ComponentQualifiedName')
    #res=get(configuration_path,'/Component/autosar_swc/test_IB/Runnable_2S','symbol')
    #res=set_(configuration_path,"In1_1s","IsService",True)
    #res=set_(configuration_path,'/Component/autosar_swc/test_IB/Runnable_2S',"symbol","runnable2Symbol")
    #print(res)
    
    #configuration_path="C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml"
    #isService=get(configuration_path,"Interface1","IsService")
    #res=get(configuration_path,"Interface1","DataElements")
    #res=add_(configuration_path,"Interface1","DataElements","DE3")
    #res=addPackageableElement(configuration_path,"SenderReceiverInterface",'/pkg/if','Interface3','IsService',True)
    #res=setDataDefaults(configuration_path,"InportsOutports","EndToEndProtectionMethod","TransformerError")
    #res=getDataDefaults(configuration_path,"InportsOutports","EndToEndProtectionMethod")
    #res=getFunction(configuration_path,"DataDictionary")
    #configuration_path="C:\\Users\\ASUS\\Documents\\MWORKS\\autosar_swc_configuration.xml"
    #res=mapFunction(configuration_path,"runnableEntity","Runnable_1s","SwAddrMethod","myCODE","SwAddrMethodForInternalData","myVAR")
    #res=mapInport(configuration_path,"RPORT_DE1","RPort","DE1","ExplicitReceive")
    #res=mapOutport(configuration_path,'PPort_DE1','PPort','DE1','ExplicitSend')
    #res=addSignal(configuration_path,"Swc_Expfcns/runnable1_subsystem/adder")
    #res=removeSignal(configuration_path,"Swc_Expfcns/runnable1_subsystem/adder")
    #res=getDataStore(configuration_path,"Swc_Expfcns/DataStoreMemeory","")
    #print(res)
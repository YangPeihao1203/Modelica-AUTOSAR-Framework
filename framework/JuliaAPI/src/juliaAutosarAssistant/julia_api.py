import os
import string
import sys
from lxml import etree as etree_
#from . import autosar_config_api as supermod_config
#from . import autosar_all_api as supermod_all
#from . import utils4ParseARXML 
import autosar_config_api as supermod_config
import autosar_all_api as supermod_all
import uuid
import re as re_
import copy
import updateARXML2Config 
from watchdog.observers import Observer
from watchdog.events import FileSystemEventHandler
import time
import subprocess
import shutil

path2Nodemap={}
nodemap2Path={}
namespaces = {'ar': 'http://autosar.org/schema/r4.0'}

"""
该函数用来匹配路径，返回匹配的路径。
参数：path，需要匹配的路径
        path2Nodemap，路径到节点的映射
比如，path=DataTypes/Double/1，path2Nodemap中有DataTypes,DataTypes/Double,DataTypes/Double/2，DataTypes/Double/3，DataTypes/Double/4
则返回DataTypes/Double
如果不匹配，返回None
"""
def get_longest_matched_path(path,path2Nodemap):
    path_list=path.split('/')
    for i in range(len(path_list),0,-1):
        path_temp="/".join(path_list[:i])
        if path_temp in path2Nodemap.keys():
            return path_temp
    return None

def extract_short_names(rootNode,parent_names=[],res={}):
    short_name_elements=rootNode.xpath('ar:SHORT-NAME', namespaces=namespaces)
    flag=False
    if len(short_name_elements)==1:
        parent_names.append(short_name_elements[0].text)
        pathAbs="/".join(parent_names)
        #if pathAbs not in path2Nodemap.keys():
        path2Nodemap[pathAbs]=rootNode
        nodemap2Path[rootNode]=pathAbs
        
        res[pathAbs]=rootNode
        flag=True
    for child in rootNode:
        extract_short_names(child,parent_names,res)
    if flag==True:
        parent_names.pop()
    
    
def intergrate2Nodes(rootNode1,rootNode2):
    tempOld=path2Nodemap.copy()
    tempNew={}
    extract_short_names(rootNode2,res=tempNew)
    record=[]
    for key in tempNew.keys():
        if key not in tempOld.keys():
            matched_path=get_longest_matched_path(key,tempOld)
            if matched_path:
                parts=key.split('/')
                index_temp=parts.index(matched_path.split('/')[0])
                result_path="/".join(parts[:index_temp+len(matched_path.split('/'))+1])
                if result_path not in record:
                    #f=open("I:\\testM\\test_configuration_testhaha2Pre.xml",'w')
                    #print(etree_.tostring(tempOld[matched_path], pretty_print=True).decode('utf-8'),file=f)
                    record.append(result_path)
                    arPackages=etree_.SubElement(tempOld[matched_path],"AR-PACKAGES")
                    arPackages.append(tempNew[result_path])

                    #f=open("I:\\testM\\test_configuration_testhaha2.xml",'w')
                    #print(etree_.tostring(path2Nodemap[matched_path], pretty_print=True).decode('utf-8'),file=f)
            else:
                result_path=key.split('/')[0]
                if result_path not in record:
                    record.append(result_path)
                    rootNode1[0].append(tempNew[result_path])
  #  f=open("I:\\testM\\test_configuration_testhaha.xml",'w')
  #  print(etree_.tostring(rootNode1, pretty_print=True).decode('utf-8'),file=f)
    return rootNode1


#写一个函数，将fileList中标明的arxml做合并，返回根节点
#注意这是lxml的根节点
def integrateNodes2One(fileList):
    if len(fileList)>0:
        parser = None
        doc = parsexml_(fileList[0], parser)
        #print(etree_.tostring(doc, pretty_print=True, encoding='unicode'))
        rootNodeTemp = doc.getroot()
        extract_short_names(rootNodeTemp)
    if len(fileList)>1:
        for file in fileList[1:]:
            parser = None
            doc = parsexml_(file, parser)
            rootNode = doc.getroot()

            implementationDataTypes=rootNode.xpath('//ar:IMPLEMENTATION-DATA-TYPE', namespaces=namespaces)
            #if len(implementationDataTypes)>0:
            #    for implementationDataType in implementationDataTypes:
            #       test=implementationDataType.getparent().getparent().getparent()
                

            rootNodeTemp=intergrate2Nodes(rootNodeTemp,rootNode)
    #print(etree_.tostring(doc, pretty_print=True, encoding='unicode'))
    return rootNodeTemp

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

def getComponentNames(arxmlPath):
    arxmlPathList=[arxmlPath]
    rootNode=integrateNodes2One(arxmlPathList)
    application_sw_component_types=rootNode.xpath('//ar:APPLICATION-SW-COMPONENT-TYPE', namespaces=namespaces)
    res=[]
    for application_sw_component_type in application_sw_component_types:
        if application_sw_component_type in nodemap2Path.keys():
            res.append(nodemap2Path[application_sw_component_type])
    #print(res)
    return res


def updateModel(arxmlPath,moConfigPath):
    arxmlPathList=[arxmlPath]
    rootNode=updateARXML2Config.integrateNodes2One(arxmlPathList)
    updateARXML2Config.updateARXML2Config(rootNode,moConfigPath)
    return True

def updateAUTOSARProperties(arxmlPath,moConfigPath,name,value):
    arxmlPathList=[arxmlPath]
    rootNodes=updateARXML2Config.integrateNodes2OneUpdateProperties(arxmlPathList,name,value)
    for rootNode in rootNodes:
        updateARXML2Config.updateARXML2Config(rootNode,moConfigPath,name,value)
    return True   



file_modefied = False
def modefiedMoFile(exePath,argvs:list,path_observed,componentName):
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
        def on_modified(self, event):
            global file_modefied
            if event.src_path.endswith(componentName+".mo"):
                file_modefied = True
                self.process.terminate()  # 终止外部进程
                
    # 假设你的C++可执行文件为 OMShell.exe
    executable_path = exePath
    # 传递给可执行文件的命令行参数
    #argv = [moPath, path_observed+"/moInfo.xml"]  # 替换成你实际的命令行参数列表
    # 使用subprocess模块启动外部进程
    #process = subprocess.Popen([executable_path] + argv, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    process = subprocess.Popen([executable_path] + argvs, stdout=subprocess.PIPE, stderr=subprocess.PIPE, universal_newlines=True)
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
    return file_modefied

def add_runnableEntity(filename, runnableName,model_parent=None):
    with open(filename, 'r') as file:
        lines = file.readlines()

    # 寻找插入位置
    insertion_index = None
    for i, line in enumerate(lines):
        if model_parent==None:
            if 'package ' in line and line.strip().startswith('package'):
                insertion_index = i+1
                break
        else:
            if "model" in line and model_parent in line:
                insertion_index=i+1
                break
        

    if insertion_index is not None:
        # 构建枚举类型定义
        runnable_definition = f'model {runnableName}\n'
        runnable_definition += f'end {runnableName};'

        # 在插入位置之前插入枚举类型定义
        lines.insert(insertion_index, runnable_definition + '\n')

        # 将修改后的内容写回文件
        with open(filename, 'w') as file:
            file.writelines(lines)
       # print(f"枚举类型 '{enum_name}' 已成功添加到文件 '{filename}' 中。")
        return True
    else:
        return False
       # print("未找到适当的插入位置。")


def createComponentAsModel(arxmlPath,ComponentName,workPath):
    # 要获取的环境变量名
    env_var_name = "OPENMODELICALIBRARY"

    # 获取环境变量值
    env_var_value = os.environ.get(env_var_name)
    library_mo_path=os.path.join(env_var_value,ComponentName+".mo")
    mo_path=os.path.join(workPath,ComponentName+".mo")
    content = """package {}
    model {}
    end {};
end {};"""
    content_=content.format(ComponentName,ComponentName,ComponentName,ComponentName)
    with open(library_mo_path,"w",encoding="utf-8") as f:
        f.write(content_)
    arxmlPathList=[arxmlPath]
    rootNode=integrateNodes2One(arxmlPathList)
    r_ports=rootNode.xpath('//ar:R-PORT-PROTOTYPE', namespaces=namespaces)
    p_ports=rootNode.xpath('//ar:P-PORT-PROTOTYPE', namespaces=namespaces)
    implicit_internal_runnable_variables=rootNode.xpath('//ar:IMPLICIT-INTER-RUNNABLE-VARIABLES', namespaces=namespaces)
    irvs=[]
    if len(implicit_internal_runnable_variables)>0:
        irvs=implicit_internal_runnable_variables[0].xpath(".//ar:VARIABLE-DATA-PROTOTYPE",namespaces=namespaces)
    runnables=rootNode.xpath("//ar:RUNNABLE-ENTITY",namespaces=namespaces)
    sysplorerBinPath=os.getenv("SysplorerBin")
    path_Oshell=sysplorerBinPath+"/../Tools/omshellTool/bin/OMShell.exe"
    argvs=[]
    argvs.append("loadModel({0})".format(ComponentName))
    path_observed=env_var_value
    path_moport_map={}
    for r_port in r_ports:
        name_rport=r_port.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
        argvs.append("addComponent({0},M2.VisibleElements.RPORT,{1}.{2})".format(name_rport,ComponentName,ComponentName))
        path_rport=nodemap2Path[r_port]
        path_moport_map[path_rport]=name_rport
    for p_port in p_ports:
        name_pport=p_port.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
        argvs.append("addComponent({0},M2.VisibleElements.PPORT,{1}.{2})".format(name_pport,ComponentName,ComponentName))
        path_pport=nodemap2Path[p_port]
        path_moport_map[path_pport]=name_pport 
    for irv in irvs:
        name_irv=irv.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
        argvs.append("addComponent({0},M2.VisibleElements.IRV,{1}.{2})".format(name_irv,ComponentName,ComponentName)) 
        path_irv=nodemap2Path[irv]
        path_moport_map[path_irv]=name_irv 

    for runnable in runnables:
        name_runnable=runnable.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
        add_runnableEntity(library_mo_path,name_runnable)
        #inport_index=0
        #outport_index=0
        access_flag=False
        data_read_access=runnable.xpath(".//ar:DATA-READ-ACCESSS",namespaces=namespaces)
        data_write_access=runnable.xpath(".//ar:DATA-WRITE-ACCESSS",namespaces=namespaces)
        read_local_variales=runnable.xpath(".//ar:READ-LOCAL-VARIABLES",namespaces=namespaces)
        write_local_variales=runnable.xpath(".//ar:WRITTEN-LOCAL-VARIABLES",namespaces=namespaces)
        if len(data_read_access)>0 or len(data_write_access)>0 or len(read_local_variales)>0 or len(write_local_variales)>0:
            argvs.append("addComponent({0},{1},{2}.{3})".format(name_runnable+"_instance",name_runnable,ComponentName,ComponentName))

        if len(data_read_access)>0:
            variable_access_data_read_list=data_read_access[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
            for variable_access_data_read in variable_access_data_read_list:
                inport_name=variable_access_data_read.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealInput,{1}.{2})".format(inport_name,ComponentName,name_runnable))
                port_prototype_ref=variable_access_data_read.xpath(".//ar:PORT-PROTOTYPE-REF",namespaces=namespaces)[0].text
                if port_prototype_ref[0]=="/":
                    port_prototype_ref=port_prototype_ref[1:]
                inport=path_moport_map.get(port_prototype_ref,"")  
                argvs.append("addConnection({0},{1},{2})".format(inport+".y_",name_runnable+"_instance."+inport_name,ComponentName+"."+ComponentName))
        
        if len(data_write_access)>0:
            variable_access_data_write_list=data_write_access[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
            for variable_access_data_read in variable_access_data_write_list:
                outport_name=variable_access_data_read.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealOutput,{1}.{2})".format(outport_name,ComponentName,name_runnable))
                port_prototype_ref=variable_access_data_read.xpath(".//ar:PORT-PROTOTYPE-REF",namespaces=namespaces)[0].text
                if port_prototype_ref[0]=="/":
                    port_prototype_ref=port_prototype_ref[1:]
                outport=path_moport_map.get(port_prototype_ref,"")  
                argvs.append("addConnection({0},{1},{2})".format(name_runnable+"_instance."+outport_name,outport,ComponentName+"."+ComponentName))

        
        if len(read_local_variales)>0:
            variable_access_data_irvread_list=read_local_variales[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
            for variable_access_data_irvread in variable_access_data_irvread_list:
                inport_name=variable_access_data_irvread.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealInput,{1}.{2})".format(inport_name,ComponentName,name_runnable))

                local_variable_ref=variable_access_data_irvread.xpath(".//ar:LOCAL-VARIABLE-REF",namespaces=namespaces)[0].text
                if local_variable_ref[0]=="/":
                    local_variable_ref=local_variable_ref[1:]
                irv=path_moport_map.get(local_variable_ref,"")  
                argvs.append("addConnection({0},{1},{2})".format(irv+".y_",name_runnable+"_instance."+inport_name,ComponentName+"."+ComponentName))
        
        if len(write_local_variales)>0:

            variable_access_data_irvwrite_list=write_local_variales[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
            for variable_access_data_irvwrite in variable_access_data_irvwrite_list:
                outport_name=variable_access_data_irvwrite.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealOutput,{1}.{2})".format(outport_name,ComponentName,name_runnable))
                
                local_variable_ref=variable_access_data_irvwrite.xpath(".//ar:LOCAL-VARIABLE-REF",namespaces=namespaces)[0].text
                if local_variable_ref[0]=="/":
                    local_variable_ref=local_variable_ref[1:]
                irv=path_moport_map.get(local_variable_ref,"")  
                argvs.append("addConnection({0},{1},{2})".format(irv+".u",name_runnable+"_instance."+outport_name,ComponentName+"."+ComponentName))
            
    argvs.append("save({0})".format(ComponentName))
    res=modefiedMoFile(path_Oshell,argvs,path_observed,ComponentName)
    shutil.copy(library_mo_path,mo_path)
    return res
    
def createCompositionAsModel(arxmlPath,ComponentName,workPath):
    # 要获取的环境变量名
    env_var_name = "OPENMODELICALIBRARY"
    sysplorerBinPath=os.getenv("SysplorerBin")
    path_Oshell=sysplorerBinPath+"/../Tools/omshellTool/bin/OMShell.exe"
    argvs=[]
    argvs.append("loadModel({0})".format(ComponentName))
    # 获取环境变量值
    env_var_value = os.environ.get(env_var_name)
    path_observed=env_var_value
    path_moport_map={}
    path_mo_runnable_map={}

    library_mo_path=os.path.join(env_var_value,ComponentName+".mo")
    mo_path=os.path.join(workPath,ComponentName+".mo")
    arxmlPathList=[arxmlPath]
    rootNode=integrateNodes2One(arxmlPathList)
    name_component_list=[]
    application_sw_component_types=rootNode.xpath("//ar:APPLICATION-SW-COMPONENT-TYPE",namespaces=namespaces)
    for application_sw_component_type in application_sw_component_types:
        name_application_sw_component=application_sw_component_type.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text 
        name_component_list.append(name_application_sw_component)

    sensor_actuator_sw_component_types=rootNode.xpath("//ar:SENSOR-ACTUATOR-SW-COMPONENT-TYPE",namespaces=namespaces)
    for sensor_actuator_sw_component_type in sensor_actuator_sw_component_types:
        name_sensor_actuator_sw_component=sensor_actuator_sw_component_type.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text 
        name_component_list.append(name_sensor_actuator_sw_component)   

    content = f"package {ComponentName}\n"
    for name_component in name_component_list:
        content+=f'    model {name_component}\n'
        content+=f'    end {name_component};\n'

    content+=f"""
    model {ComponentName}
    end {ComponentName};
end {ComponentName};
"""
    with open(library_mo_path,"w",encoding="utf-8") as f:
        f.write(content)



    for application_sw_component_type in application_sw_component_types:
        name_application_sw_component=application_sw_component_type.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text 
        r_ports=application_sw_component_type.xpath('.//ar:R-PORT-PROTOTYPE', namespaces=namespaces)
        p_ports=application_sw_component_type.xpath('.//ar:P-PORT-PROTOTYPE', namespaces=namespaces)
        implicit_internal_runnable_variables=application_sw_component_type.xpath('.//ar:IMPLICIT-INTER-RUNNABLE-VARIABLES', namespaces=namespaces)
        irvs=[]
        if len(implicit_internal_runnable_variables)>0:
            irvs=implicit_internal_runnable_variables[0].xpath(".//ar:VARIABLE-DATA-PROTOTYPE",namespaces=namespaces)
        runnables=application_sw_component_type.xpath(".//ar:RUNNABLE-ENTITY",namespaces=namespaces)
        for r_port in r_ports:
            name_rport=r_port.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            argvs.append("addComponent({0},M2.VisibleElements.RPORT,{1}.{2})".format(name_rport,ComponentName,name_application_sw_component))
            path_rport=nodemap2Path[r_port]
            path_moport_map[path_rport]=name_rport
        for p_port in p_ports:
            name_pport=p_port.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            argvs.append("addComponent({0},M2.VisibleElements.PPORT,{1}.{2})".format(name_pport,ComponentName,name_application_sw_component))
            path_pport=nodemap2Path[p_port]
            path_moport_map[path_pport]=name_pport 
        for irv in irvs:
            name_irv=irv.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            argvs.append("addComponent({0},M2.VisibleElements.IRV,{1}.{2})".format(name_irv,ComponentName,name_application_sw_component)) 
            path_irv=nodemap2Path[irv]
            path_moport_map[path_irv]=name_irv 

        for runnable in runnables:
            name_runnable=runnable.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            model_parent=name_application_sw_component
            add_runnableEntity(library_mo_path,name_runnable,model_parent)
            #inport_index=0
            #outport_index=0
            #access_flag=False
            data_read_access=runnable.xpath(".//ar:DATA-READ-ACCESSS",namespaces=namespaces)
            data_write_access=runnable.xpath(".//ar:DATA-WRITE-ACCESSS",namespaces=namespaces)
            read_local_variales=runnable.xpath(".//ar:READ-LOCAL-VARIABLES",namespaces=namespaces)
            write_local_variales=runnable.xpath(".//ar:WRITTEN-LOCAL-VARIABLES",namespaces=namespaces)
            if len(data_read_access)>0 or len(data_write_access)>0 or len(read_local_variales)>0 or len(write_local_variales)>0:
                argvs.append("addComponent({0},{1},{2}.{3})".format(name_runnable+"_instance",name_runnable,ComponentName,name_application_sw_component))

            if len(data_read_access)>0:
                variable_access_data_read_list=data_read_access[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
                for variable_access_data_read in variable_access_data_read_list:
                    inport_name=variable_access_data_read.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                    argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealInput,{1}.{2}.{3})".format(inport_name,ComponentName,name_application_sw_component,name_runnable))
                    port_prototype_ref=variable_access_data_read.xpath(".//ar:PORT-PROTOTYPE-REF",namespaces=namespaces)[0].text
                    if port_prototype_ref[0]=="/":
                        port_prototype_ref=port_prototype_ref[1:]
                    inport=path_moport_map.get(port_prototype_ref,"")  
                    argvs.append("addConnection({0},{1},{2})".format(inport+".y_",name_runnable+"_instance."+inport_name,ComponentName+"."+name_application_sw_component))
            
            if len(data_write_access)>0:
                variable_access_data_write_list=data_write_access[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
                for variable_access_data_read in variable_access_data_write_list:
                    outport_name=variable_access_data_read.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                    argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealOutput,{1}.{2}.{3})".format(outport_name,ComponentName,name_application_sw_component,name_runnable))
                    port_prototype_ref=variable_access_data_read.xpath(".//ar:PORT-PROTOTYPE-REF",namespaces=namespaces)[0].text
                    if port_prototype_ref[0]=="/":
                        port_prototype_ref=port_prototype_ref[1:]
                    outport=path_moport_map.get(port_prototype_ref,"")  
                    argvs.append("addConnection({0},{1},{2})".format(name_runnable+"_instance."+outport_name,outport,ComponentName+"."+name_application_sw_component))

            
            if len(read_local_variales)>0:
                variable_access_data_irvread_list=read_local_variales[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
                for variable_access_data_irvread in variable_access_data_irvread_list:
                    inport_name=variable_access_data_irvread.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                    argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealInput,{1}.{2}.{3})".format(inport_name,ComponentName,name_application_sw_component,name_runnable))

                    local_variable_ref=variable_access_data_irvread.xpath(".//ar:LOCAL-VARIABLE-REF",namespaces=namespaces)[0].text
                    if local_variable_ref[0]=="/":
                        local_variable_ref=local_variable_ref[1:]
                    irv=path_moport_map.get(local_variable_ref,"")  
                    argvs.append("addConnection({0},{1},{2})".format(irv+".y_",name_runnable+"_instance."+inport_name,ComponentName+"."+name_application_sw_component))
            
            if len(write_local_variales)>0:

                variable_access_data_irvwrite_list=write_local_variales[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
                for variable_access_data_irvwrite in variable_access_data_irvwrite_list:
                    outport_name=variable_access_data_irvwrite.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                    argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealOutput,{1}.{2}.{3})".format(outport_name,ComponentName,name_application_sw_component,name_runnable))
                    
                    local_variable_ref=variable_access_data_irvwrite.xpath(".//ar:LOCAL-VARIABLE-REF",namespaces=namespaces)[0].text
                    if local_variable_ref[0]=="/":
                        local_variable_ref=local_variable_ref[1:]
                    irv=path_moport_map.get(local_variable_ref,"")  
                    argvs.append("addConnection({0},{1},{2})".format(irv+".u",name_runnable+"_instance."+outport_name,ComponentName+"."+name_application_sw_component))
        


    for sensor_actuator_sw_component_type in sensor_actuator_sw_component_types:
        name_actuator_sw_component=sensor_actuator_sw_component_type.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text 

        r_ports=sensor_actuator_sw_component_type.xpath('.//ar:R-PORT-PROTOTYPE', namespaces=namespaces)
        p_ports=sensor_actuator_sw_component_type.xpath('.//ar:P-PORT-PROTOTYPE', namespaces=namespaces)
        implicit_internal_runnable_variables=sensor_actuator_sw_component_type.xpath('.//ar:IMPLICIT-INTER-RUNNABLE-VARIABLES', namespaces=namespaces)
        irvs=[]
        if len(implicit_internal_runnable_variables)>0:
            irvs=implicit_internal_runnable_variables[0].xpath(".//ar:VARIABLE-DATA-PROTOTYPE",namespaces=namespaces)
        runnables=sensor_actuator_sw_component_type.xpath(".//ar:RUNNABLE-ENTITY",namespaces=namespaces)
        for r_port in r_ports:
            name_rport=r_port.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            argvs.append("addComponent({0},M2.VisibleElements.RPORT,{1}.{2})".format(name_rport,ComponentName,name_actuator_sw_component))
            path_rport=nodemap2Path[r_port]
            path_moport_map[path_rport]=name_rport
        for p_port in p_ports:
            name_pport=p_port.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            argvs.append("addComponent({0},M2.VisibleElements.PPORT,{1}.{2})".format(name_pport,ComponentName,name_actuator_sw_component))
            path_pport=nodemap2Path[p_port]
            path_moport_map[path_pport]=name_pport 
        for irv in irvs:
            name_irv=irv.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            argvs.append("addComponent({0},M2.VisibleElements.IRV,{1}.{2})".format(name_irv,ComponentName,name_actuator_sw_component)) 
            path_irv=nodemap2Path[irv]
            path_moport_map[path_irv]=name_irv 

        for runnable in runnables:
            name_runnable=runnable.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            model_parent=name_actuator_sw_component
            add_runnableEntity(library_mo_path,name_runnable,model_parent)
            #inport_index=0
            #outport_index=0
            #access_flag=False
            data_read_access=runnable.xpath(".//ar:DATA-READ-ACCESSS",namespaces=namespaces)
            data_write_access=runnable.xpath(".//ar:DATA-WRITE-ACCESSS",namespaces=namespaces)
            read_local_variales=runnable.xpath(".//ar:READ-LOCAL-VARIABLES",namespaces=namespaces)
            write_local_variales=runnable.xpath(".//ar:WRITTEN-LOCAL-VARIABLES",namespaces=namespaces)
            if len(data_read_access)>0 or len(data_write_access)>0 or len(read_local_variales)>0 or len(write_local_variales)>0:
                argvs.append("addComponent({0},{1},{2}.{3})".format(name_runnable+"_instance",name_runnable,ComponentName,name_actuator_sw_component))

            if len(data_read_access)>0:
                variable_access_data_read_list=data_read_access[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
                for variable_access_data_read in variable_access_data_read_list:
                    inport_name=variable_access_data_read.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                    argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealInput,{1}.{2}.{3})".format(inport_name,ComponentName,name_actuator_sw_component,name_runnable))
                    port_prototype_ref=variable_access_data_read.xpath(".//ar:PORT-PROTOTYPE-REF",namespaces=namespaces)[0].text
                    if port_prototype_ref[0]=="/":
                        port_prototype_ref=port_prototype_ref[1:]
                    inport=path_moport_map.get(port_prototype_ref,"")  
                    argvs.append("addConnection({0},{1},{2})".format(inport+".y_",name_runnable+"_instance."+inport_name,ComponentName+"."+name_actuator_sw_component))
            
            if len(data_write_access)>0:
                variable_access_data_write_list=data_write_access[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
                for variable_access_data_read in variable_access_data_write_list:
                    outport_name=variable_access_data_read.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                    argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealOutput,{1}.{2}.{3})".format(outport_name,ComponentName,name_actuator_sw_component,name_runnable))
                    port_prototype_ref=variable_access_data_read.xpath(".//ar:PORT-PROTOTYPE-REF",namespaces=namespaces)[0].text
                    if port_prototype_ref[0]=="/":
                        port_prototype_ref=port_prototype_ref[1:]
                    outport=path_moport_map.get(port_prototype_ref,"")  
                    argvs.append("addConnection({0},{1},{2})".format(name_runnable+"_instance."+outport_name,outport,ComponentName+"."+name_actuator_sw_component))

            
            if len(read_local_variales)>0:
                variable_access_data_irvread_list=read_local_variales[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
                for variable_access_data_irvread in variable_access_data_irvread_list:
                    inport_name=variable_access_data_irvread.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                    argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealInput,{1}.{2}.{3})".format(inport_name,ComponentName,name_actuator_sw_component,name_runnable))

                    local_variable_ref=variable_access_data_irvread.xpath(".//ar:LOCAL-VARIABLE-REF",namespaces=namespaces)[0].text
                    if local_variable_ref[0]=="/":
                        local_variable_ref=local_variable_ref[1:]
                    irv=path_moport_map.get(local_variable_ref,"")  
                    argvs.append("addConnection({0},{1},{2})".format(irv+".y_",name_runnable+"_instance."+inport_name,ComponentName+"."+name_actuator_sw_component))
            
            if len(write_local_variales)>0:

                variable_access_data_irvwrite_list=write_local_variales[0].xpath(".//ar:VARIABLE-ACCESS",namespaces=namespaces)
                for variable_access_data_irvwrite in variable_access_data_irvwrite_list:
                    outport_name=variable_access_data_irvwrite.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
                    argvs.append("addComponent({0},Modelica.Blocks.Interfaces.RealOutput,{1}.{2}.{3})".format(outport_name,ComponentName,name_actuator_sw_component,name_runnable))
                    
                    local_variable_ref=variable_access_data_irvwrite.xpath(".//ar:LOCAL-VARIABLE-REF",namespaces=namespaces)[0].text
                    if local_variable_ref[0]=="/":
                        local_variable_ref=local_variable_ref[1:]
                    irv=path_moport_map.get(local_variable_ref,"")  
                    argvs.append("addConnection({0},{1},{2})".format(irv+".u",name_runnable+"_instance."+outport_name,ComponentName+"."+name_actuator_sw_component))        



    composition_sw_component_types=rootNode.xpath("//ar:COMPOSITION-SW-COMPONENT-TYPE",namespaces=namespaces)
    if len(composition_sw_component_types)>0:
        composition_sw_component=composition_sw_component_types[0]
        r_port_compositions=composition_sw_component.xpath(".//ar:R-PORT-PROTOTYPE",namespaces=namespaces)
        p_port_compositions=composition_sw_component.xpath(".//ar:P-PORT-PROTOTYPE",namespaces=namespaces)
        for r_port_composition in r_port_compositions:
            name_rport_composition=r_port_composition.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            argvs.append("addComponent({0},M2.VisibleElements.RPORT,{1}.{2})".format(name_rport_composition,ComponentName,ComponentName))
        for p_port_composition in p_port_compositions:
            name_pport_composition=p_port_composition.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            argvs.append("addComponent({0},M2.VisibleElements.PPORT,{1}.{2})".format(name_pport_composition,ComponentName,ComponentName))
        components=composition_sw_component.xpath(".//ar:COMPONENTS",namespaces=namespaces)[0]
        sw_component_prototype_list=components.xpath(".//ar:SW-COMPONENT-PROTOTYPE",namespaces=namespaces)
        for sw_component_prototype in sw_component_prototype_list:
            name_component=sw_component_prototype.xpath(".//ar:SHORT-NAME",namespaces=namespaces)[0].text
            value_type_tref=sw_component_prototype.xpath(".//ar:TYPE-TREF",namespaces=namespaces)[0].text.split("/")[-1]
            argvs.append("addComponent({0},{1},{2})".format(name_component,value_type_tref,ComponentName+"."+ComponentName))

        connectors_composition=composition_sw_component.xpath(".//ar:CONNECTORS",namespaces=namespaces)
        if len(connectors_composition)>0:
            connector_composition=connectors_composition[0]
            assembly_sw_connectors=connector_composition.xpath(".//ar:ASSEMBLY-SW-CONNECTOR",namespaces=namespaces)
            for assembly_sw_connector in assembly_sw_connectors:
                provider_iref=assembly_sw_connector.xpath(".//ar:PROVIDER-IREF",namespaces=namespaces)[0]
                name_provider_model=provider_iref.xpath(".//ar:CONTEXT-COMPONENT-REF",namespaces=namespaces)[0].text.split("/")[-1]
                name_provider_port=provider_iref.xpath(".//ar:TARGET-P-PORT-REF",namespaces=namespaces)[0].text.split("/")[-1]
                requester_iref=assembly_sw_connector.xpath(".//ar:REQUESTER-IREF",namespaces=namespaces)[0]
                name_require_model=requester_iref.xpath(".//ar:CONTEXT-COMPONENT-REF",namespaces=namespaces)[0].text.split("/")[-1]
                name_require_port=requester_iref.xpath(".//ar:TARGET-R-PORT-REF",namespaces=namespaces)[0].text.split("/")[-1]
                argvs.append("addConnection({0},{1},{2})".format(name_provider_model+"."+name_provider_port,name_require_model+"."+name_require_port+".u",ComponentName+"."+ComponentName))
            


    else:
        pass


    argvs.append("save({0})".format(ComponentName))
    res=modefiedMoFile(path_Oshell,argvs,path_observed,ComponentName)
    shutil.copy(library_mo_path,mo_path)
    return res

if __name__ == '__main__':
    print(getComponentNames("I:\\testM\\testGenerate\\autosar_swc_expfcns.arxml"))
    #print(getComponentNames("I:\\testM\\testGenerate\\autosar_swc_expfcns.arxml"))
    #updateModel("I:\\testM\\testGenerate\\autosar_swc_expfcns.arxml","C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml")
    #updateAUTOSARProperties("I:\\testM\\ARXMLS\\test_datatype.arxml","C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml","","")
    updateAUTOSARProperties("I:\\testM\\ARXMLS\\test_datatype.arxml","C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml","","")
    #updateAUTOSARProperties("I:\\testM\\testGenerate\\autosar_swc_expfcns.arxml","C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml","","")
    #updateAUTOSARProperties("I:\\testM\\ARXMLS\\test_datatype.arxml","C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml","RootPath",["/DataTypes/SwAddrMethods/CONST"])
    #updateAUTOSARProperties("I:\\testM\\ARXMLS\\test_datatype.arxml","C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml","ReadOnly",False)
    #updateAUTOSARProperties("I:\\testM\\ARXMLS\\test_datatype.arxml","C:\\Users\\ASUS\\Documents\\MWORKS\\Swc_Expfcns_configuration.xml","Package",["/DataTypes/SwAddrMethods"])
    
    #arxmlPath="I:\\testM\\ARXMLS\\ARXMLS-单独整个文件\\autosar_swc.arxml"
    #arxmlPath="I:\\testM\\ARXMLS\\ThrottlePositionControlComposition.arxml"
    #ComponentName="testCompositionyph"
    #workPath="C:\\Users\\ASUS\\Desktop\\test"
    #res=createComponentAsModel(arxmlPath,ComponentName,workPath)
    #res=createCompositionAsModel(arxmlPath,ComponentName,workPath)
    #print(res)
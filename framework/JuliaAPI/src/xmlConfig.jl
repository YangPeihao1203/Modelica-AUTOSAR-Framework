ENV["PYTHON"]=ENV["AUTOSARPYTHON37"]
using PyCall



function getWorkPath()
    userName=ENV["USERNAME"]
    workPath=string("C:\\Users\\",userName,"\\Documents\\MWORKS")
    return workPath
end


module autosar
    module api
        export validateModel,syncModel
        using PyCall
        path_python=joinpath( @__DIR__,"juliaAutosarAssistant")
        pushfirst!(PyVector(pyimport("sys")."path"),path_python)
        config_api=pyimport("config_api")
        struct ConfigObj
            configPath::String
            moPath::String
            moExamplePath::String
        end
        struct ModelicaMapping
            configPath::String
        end 

        function getAUTOSARProperties(model::String)
            configPath=string(model,"_configuration.xml")
            moPath=string(model,".mo")
            moExamplePath=string(model,"_Example.mo")
            return ConfigObj(configPath,moPath,moExamplePath)
        end

        function getModelicaMapping(model::String)
            configPath=string(model,"_configuration.xml")
            return ModelicaMapping(configPath)            
        end


        function getWorkPath()
            userName = ENV["USERNAME"]
            workPath = "C:\\Users\\$userName\\Documents\\MWORKS"
            return workPath
        end
        function validateModel(modelName::String)
            config_api=pyimport("config_api")
            workPath=getWorkPath()
            #println("workPath:",workPath)
            cd(workPath)
            configName=string(modelName,"_configuration.xml")
            if isfile(configName)
                results=config_api.validateModel(configName)
                #for result in results
                    #println(result)
                #end 
            else
                println("file not exits!")
            end
            return results
        end

        #目前本函数可以直接返回空
        function syncModel(modelName::String)
            return true
        end

        #删除
        function delete(model)
            config_api=pyimport("config_api")
            res=false
            workPath=getWorkPath()
            cd(workPath)
            #configName=string(arProps.configPath,"_configuration.xml")
            configName=string(model,"_configuration.xml")
            if isfile(configName)
                res=config_api.api_delete(configName)
            else
                println("file not exits!")
            end
            return res
        end

        modelPath=""
        function openExample(modelPathVal)
            global modelPath=modelPathVal
        end

        function create(model)
            return create(model,"default","","")
        end

        function create(model,mode)
            return create(model,mode,"","")
        end

        function create(model,mode,Name,Value)
            #println("helloWorld")
            config_api=pyimport("config_api")
            global modelPath
            res=false
            workPath=getWorkPath()
            cd(workPath)
            #configName=string(arProps.configPath,"_configuration.xml")
            configName=string(model,"_configuration.xml")
            if isfile(configName)
                res=config_api.api_create(configName,modelPath,mode,Name,Value)
            else
                println("file not exits!")
            end
            #println(modelPath)
            res=true
        end
        
    end
end


function deleteUnmappedComponents(arProps::autosar.api.ConfigObj)
    config_api=pyimport("config_api")
    res=false
    workPath=getWorkPath()
    cd(workPath)
    #configName=string(arProps.configPath,"_configuration.xml")
    configName=arProps.configPath
    if isfile(configName)
        res=config_api.deleteUnmappedComponents(configName)
    else
        println("file not exits!")
    end
    return res
end

function get(arProps,elementPath,property)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=arProps.configPath
    if isfile(configName)
        res=config_api.get(configName,elementPath,property)
    else
        res=""
        println("file not exits!")
    end   
    return res
    
end

function set(arProps,elementPath,property,value)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=arProps.configPath
    if isfile(configName)
        res=config_api.set_(configName,elementPath,property,value)
    else
        res=false
        println("file not exits!")
    end   
    return res
end

function find(arProps,rootPath,category,pathType,valuePathType)

    return find(arProps,rootPath,category,"","",pathType,valuePathType)
end

function find(arProps,rootPath,category,property,valueProperty,pathType,valuePathType)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=arProps.configPath
    if pathType!="PathType"
        pathType_temp=pathType
        valuePathType_temp=valuePathType
        pathType="PathType"
        valuePathType=valueProperty
        property=pathType_temp
        valueProperty=valuePathType_temp
    end
    if isfile(configName)
        res=config_api.find(configName,rootPath,category,property,valueProperty,pathType,valuePathType)
    else
        res=""
        println("file not exits!")
    end   
    return res    
end

function delete(arProps,elementPath)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=arProps.configPath
    if isfile(configName)
        res=config_api.delete(configName,elementPath)
    else
        res=""
        println("file not exits!")
    end   
    return res    
end

function add(arProps,parentPath,property,name)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=arProps.configPath
    if isfile(configName)
        res=config_api.add_(configName,parentPath,property,name)
    else
        res=""
        println("file not exits!")
    end   
    return res       
end

function addPackageableElement(arProps,category,package,name)
    return addPackageableElement(arProps,category,package,name,"",false)
end

function addPackageableElement(arProps,category,package,name,property,value)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=arProps.configPath
    if isfile(configName)
        res=config_api.addPackageableElement(configName,category,package,name,property,value)
    else
        res=false
        println("file not exits!")
    end   
    return res      
end

function getInternalDataPackaging(slMap)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        res=config_api.getInternalDataPackaging(configName)
    else
        res=""
        println("file not exits!")
    end   
    return res      
end

function setInternalDataPackaging(slMap,value)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        res=config_api.setInternalDataPackaging(configName,value)
    else
        res=false
        println("file not exits!")
    end   
    return res       
end

function setDataDefaults(slMap,elementCategory,property,value)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        res=config_api.setDataDefaults(configName,elementCategory,property,value)
    else
        res=false
        println("file not exits!")
    end   
    return res      
end

function getDataDefaults(slMap,elementCategory,property)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        res=config_api.getDataDefaults(configName,elementCategory,property)
    else
        res=""
        println("file not exits!")
    end   
    return res      
end

function getFunction(slMap,moEntryPointFunction)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.getFunction(configName,moEntryPointFunction)
    else
        res=""
        println("file not exits!")
    end   
    return res    
end

function mapFunction(slMap,moEntryPointFunction,arRunnableEntity,swAddrMethod="",swAddrMethod_name="",swAddrMethodForInternalData="",swAddrMethodForInternalData_name="")
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.mapFunction(configName,moEntryPointFunction,arRunnableEntity,swAddrMethod,swAddrMethod_name,swAddrMethodForInternalData,swAddrMethodForInternalData_name)
    else
        res=false
        println("file not exits!")
    end   
    return res      
end

function getInport(slMap,moRportName)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.getInport(configName,moRportName)
    else
        res=["","",""]
        println("file not exits!")
    end   
    return res       
end

function mapInport(slMap,moInport,arRPort,arElement,dataAccessMode)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.mapInport(configName,moInport,arRPort,arElement,dataAccessMode)
    else
        res=false
        println("file not exits!")
    end   
    return res      
end

function getOutport(slMap,moPportName)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.getOutport(configName,moPportName)
    else
        res=["","",""]
        println("file not exits!")
    end   
    return res       
end

function mapOutport(slMap,moOutport,arPPort,arElement,dataAccessMode)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.mapOutport(configName,moOutport,arPPort,arElement,dataAccessMode)
    else
        res=false
        println("file not exits!")
    end   
    return res      
end

function getDataTransfer(slMap,moIrv)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.getDataTransfer(configName,moIrv)
    else
        res=["",""]
        println("file not exits!")
    end   
    return res     
end

function setDataTransfer(slMap,moIrv,arIrv,irvAccessMode)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.setDataTransfer(configName,moIrv,arIrv,irvAccessMode)
    else
        res=false
        println("file not exits!")
    end   
    return res      
end

function mapState(slMap,moStateOwnerBlock,moState,arVarType,Name,Value)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.mapState(configName,moStateOwnerBlock,moState,arVarType,Name,Value)
    else
        res=false
        println("file not exits!")
    end   
    return res         
end

function getState(slMap,moStateOwnerBlock,moState)
        return getState(slMap,moStateOwnerBlock,moState,"")
end

function getState(slMap,moStateOwnerBlock,moState,arProperty)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.getState(configName,moStateOwnerBlock,moState,arProperty)
    else
        res=""
        println("file not exits!")
    end   
    return res     
end

function mapParameter(slMap,moParameter,arParamType)
    return mapParameter(slMap,moParameter,arParamType,"","")
end

function mapParameter(slMap,moParameter,arParamType,Name,Value)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.mapParameter(configName,moParameter,arParamType,Name,Value)
    else
        res=false
        println("file not exits!")
    end   
    return res        
end

function getParameter(slMap,moParameter)
    return getParameter(slMap,moParameter,"")
end

function getParameter(slMap,moParameter,arProperty)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.getParameter(configName,moParameter,arProperty)
    else
        res=""
        println("file not exits!")
    end   
    return res    
end

function addSignal(slMap,outPortPath)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.addSignal(configName,outPortPath)
    else
        res=false
        println("file not exits!")
    end   
    return res     
end

function removeSignal(slMap,outPortPath)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.removeSignal(configName,outPortPath)
    else
        res=false
        println("file not exits!")
    end   
    return res     
end

function getSignal(slMap,outPortPath)
    return getSignal(slMap,outPortPath,"")
end

function getSignal(slMap,outPortPath,arProperty)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.getSignal(configName,outPortPath,arProperty)
    else
        res=""
        println("file not exits!")
    end   
    return res     
end

function mapSignal(slMap,outPortPath,arVarType)
    return mapSignal(slMap,outPortPath,arVarType,"","")
end

function mapSignal(slMap,outPortPath,arVarType,Name,Value)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.mapSignal(configName,outPortPath,arVarType,Name,Value)
    else
        res=false
        println("file not exits!")
    end   
    return res     
end

function getDataStore(slMap,moPath)
    return getDataStore(slMap,moPath,"")
end

function getDataStore(slMap,moPath,arProperty)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.getDataStore(configName,moPath,arProperty)
    else
        res=""
        println("file not exits!")
    end   
    return res      
end

function mapDataStore(slMap,moPath,arVarType)
    return mapDataStore(slMap,moPath,arVarType,"","")
end

function mapDataStore(slMap,moPath,arVarType,Name,Value)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.mapDataStore(configName,moPath,arVarType,Name,Value)
    else
        res=false
        println("file not exits!")
    end   
    return res      
end

function getFunctionCaller(slMap,moFcnName)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.getFunctionCaller(configName,moFcnName)
    else
        res=["",""]
        println("file not exits!")
    end   
    return res     
end

function mapFunctionCaller(slMap,moFcnName,arPortName,arOperationName)
    config_api=pyimport("config_api")
    workPath=getWorkPath()
    cd(workPath)
    configName=slMap.configPath
    if isfile(configName)
        return config_api.mapFunctionCaller(configName,moFcnName,arPortName,arOperationName)
    else
        res=false
        println("file not exits!")
    end   
    return res  
end

function createEnumeration(arProps,name,applicationDataTypePath)
    config_api=pyimport("config_api")
    moName=arProps.moPath
    moExamplePath=arProps.moExamplePath
    if isfile(moName)
        res=config_api.createEnumeration(moName,name,"","",applicationDataTypePath)
    elseif isfile(moExamplePath)
        res=config_api.createEnumeration(moExamplePath,name,"","",applicationDataTypePath)
    else
        res=false
        println("file not exits")
    end
    return res
end

function createEnmeuration(arProps,name,compuMethodPath,implementaitonDataTypePath)
    config_api=pyimport("config_api")
    moName=arProps.moPath
    moExamplePath=arProps.moExamplePath
    
    if isfile(moName)
        res=config_api.createEnumeration(moName,name,compuMethodPath,implementaitonDataTypePath,"")
    elseif isfile(moExamplePath)
        res=config_api.createEnumeration(moExamplePath,name,compuMethodPath,implementaitonDataTypePath,"")
    else
        res=false
        println("file not exits")
    end
    return res    
end

function createNumericType(arProps,name,applicationDataTypePath)
    return createEnumeration(arProps,name,applicationDataTypePath)
end

function createNumericType(arProps,name,compuMethodPath,implementaitonDataTypePath)
    return createEnmuration(arProps,name,compuMethodPath,implementaitonDataTypePath)
end


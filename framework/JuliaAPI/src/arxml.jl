#ENV["QT_PLUGIN_PATH"] = "D:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\plugins"
#using Libdl
#lib_path = "D:\\Program Files\\MWORKS SDK 2023b(vs2017)\\bin\\win_msvc2017x64\\Release\\JuliaFunctions.dll" #动态库路径
#lib = Libdl.dlopen(lib_path)
ENV["PYTHON"]=ENV["AUTOSARPYTHON37"]
using PyCall
#=
function __init__()
    path_python=joinpath( @__DIR__,"juliaAutosarAssistant")
    pushfirst!(PyVector(pyimport("sys")."path"),path_python)
end
=#

module arxml
    export importer, ARXMLObj
    struct ARXMLObj
        arxmlPath::String
    end
    function importer(filepath::String)
        return ARXMLObj(filepath)
    end
end

function getComponentNames(arxmlObj::arxml.ARXMLObj)
    julia_api=pyimport("julia_api")
    if '\\' in arxmlObj.arxmlPath
        names=julia_api.getComponentNames(arxmlObj.arxmlPath)
    else 
        path=pwd()
        
        if isfile(arxmlObj.arxmlPath)
            names=julia_api.getComponentNames(arxmlObj.arxmlPath)
        else
            println("Thie file not exits")
            return 
        end
    end
    return names
end


#先不管架构模型的导入和更新，因为架构模型是2024才开始支持的
function updateModel(arxmlObj::arxml.ARXMLObj,moModelName)
    julia_api=pyimport("julia_api")
    res=false
    workPath=getWorkPath()
    cd(workPath)
    configName=string(moModelName,"_configuration.xml")
    if !isfile(arxmlObj.arxmlPath) 
        println("arxml not exits")
        res=false
    elseif !isfile(configName)
        println("modelica xml not exits")
        res=false
    else
        return julia_api.updateModel(arxmlObj.arxmlPath,configName)
    end
    return res
end

function updateAUTOSARProperties(ar,modelname)
    return updateAUTOSARProperties(ar,modelname,"","")
end

function updateAUTOSARProperties(arxmlObj,modelname,Name,Value)
    julia_api=pyimport("julia_api")
    res=false
    workPath=getWorkPath()
    cd(workPath)
    configName=string(modelname,"_configuration.xml")
    if !isfile(arxmlObj.arxmlPath) 
        println("arxml not exits")
        res=false
    elseif !isfile(configName)
        println("modelica xml not exits")
        res=false
    else
        return julia_api.updateAUTOSARProperties(arxmlObj.arxmlPath,configName,Name,Value)
    end
    return res
end


function createComponentAsModel(ar,ComponentName)
    julia_api=pyimport("julia_api")
    res=false
    workPath=pwd()
    if isfile(ar.arxmlPath)
        res=julia_api.createComponentAsModel(ar.arxmlPath,ComponentName,workPath)
    else
        println("file not exist")
        res=false
    end
    return res

end

function createCompositionAsModel(ar,ComponentName)
    julia_api=pyimport("julia_api")
    res=false
    workPath=pwd()
    if isfile(ar.arxmlPath)
        res=julia_api.createCompositionAsModel(ar.arxmlPath,ComponentName,workPath)
    else
        println("file not exist")
        res=false
    end
    return res

end



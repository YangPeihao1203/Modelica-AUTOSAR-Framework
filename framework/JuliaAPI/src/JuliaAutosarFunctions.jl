ENV["QT_PLUGIN_PATH"] = ENV["QT_JULIA"]
module JuliaAutosarFunctions
ENV["QT_PLUGIN_PATH"] = ENV["QT_JULIA"]
function __init__()
    path_python=joinpath( @__DIR__,"juliaAutosarAssistant")
    pushfirst!(PyVector(pyimport("sys")."path"),path_python)
    global ENV
    ENV["QT_PLUGIN_PATH"] = ENV["QT_JULIA"]
    ENV["PYTHON"]=ENV["AUTOSARPYTHON37"]
end
using Libdl
#=
if isdefined(@__MODULE__, :arxml)
    arxml isa Module || error("VectorFunctions is present and it is not a Module")
    println("test1")
else
    include("arxml.jl")
    println(test2)
end
include("modelicaModel.jl")

if isdefined(@__MODULE__, :autosar)
    autosar isa Module || error("VectorFunctions is present and it is not a Module")
else
    include("xmlConfig.jl")
end
=#
include("uiCall.jl")
export autosar_ui_launch

include("arxml.jl")
#include("modelicaModel.jl")
#include("xmlConfig.jl")

export arxml,importer,getComponentNames,updateModel,updateAUTOSARProperties,createComponentAsModel,createCompositionAsModel


include("modelicaModel.jl")
export overflowed


include("xmlConfig.jl")
export autosar,api,validateModel,getAUTOSARProperties,get,getAUTOSARProperties,getModelicaMapping,syncModel,delete,openExample,create
export deleteUnmappedComponents,set,find,add,addPackageableElement,getInternalDataPackaging,setInternalDataPackaging,setDataDefaults
export getDataDefaults,getFunction,mapFunction,getInport,mapInport,getOutport,mapOutport,getDataTransfer,setDataTransfer,mapState,getState
export mapParameter,getParameter,addSignal,removeSignal,getSignal,removeSignal,mapSignal,getDataStore,mapDataStore,getFunctionCaller,createEnumeration,createNumericType
export mapFunctionCaller

end # module JuliaAutosarFunctions


println("Hello JuliaAutosarFunctions");

#filepath = "C:\\Users\\ASUS\\Desktop\\test\\M2\\Examples\\autosar_swc_Example.mo"
#autosar_ui_launch(filepath)
#=
#1.测试arxml.importer()函数
#2.测试argetComponentNames()函数
cd("C:\\Users\\ASUS\\Documents\\MWORKS")
#ar = arxml.importer("I:\\testM\\testGenerate\\autosar_swc_expfcns.arxml")
ar = JuliaAutosarFunctions.arxml.importer("autosar_swc_expfcns.arxml")
names=JuliaAutosarFunctions.getComponentNames(ar)
println(names)
=#

#=
#3.测试overflowed()函数
isOverFload=overflowed("test")
println(isOverFload)
=#

#=
#4.测试validateModel()函数
autosar.api.validateModel("Swc_Expfcns")
=#

#=
#5.测试syncModel()函数
autosar.api.syncModel("Swc_Expfcns")
=#

#=
#6.测试autosar.api.getAUTOSARProperties()
arProps=autosar.api.getAUTOSARProperties("autosar_swc")
#7.测试deleteUnmappedComponents()
res=deleteUnmappedComponents(arProps)
println(res)
=#

#=
#8.测试get()函数
model="Swc_Expfcns"
arProps=autosar.api.getAUTOSARProperties(model)
#isService=get(arProps,"Interface1","IsService")
elements=get(arProps,"Interface1","DataElements")
=#

#=
#9. 测试set()函数
model="autosar_swc"
arProps=autosar.api.getAUTOSARProperties(model)
#set(arProps,"In1_1s","IsService",false)
set(arProps,"/Component/autosar_swc/test_IB/Runnable_2S","symbol","runnable2")
=#

#=
#10.测试find()函数
model="Swc_Expfcns"
arProps=autosar.api.getAUTOSARProperties(model)
ifPaths = find(arProps,[],"SenderReceiverInterface","IsService",false,"PathType","FullyQualified")
#ifPaths = find(arProps,[],"SenderReceiverInterface","PathType","FullyQualified")
=#

#=
#11. 测试delete()函数
model="Swc_Expfcns"
arProps=autosar.api.getAUTOSARProperties(model)
result=delete(arProps,"Interface1")
ifPaths = find(arProps,[],"SenderReceiverInterface","PathType","FullyQualified")
=#

#=
#12.测试add()函数
model="Swc_Expfcns"
arProps=autosar.api.getAUTOSARProperties(model)
add(arProps,"Interface1","DataElements","DE3")
get(arProps,"Interface1","DataElements")
=#

#=
#13. 测试addPackagebleElement()函数
model="Swc_Expfcns"
arProps=autosar.api.getAUTOSARProperties(model)
#addPackageableElement(arProps,"SenderReceiverInterface","/pkg/if","Interface3","IsService",true)
addPackageableElement(arProps,"SwAddrMethod","/Compony/Powertrain/DataTypes/SwAddrMethods","myCODE","SectionType","Code")
=#

#=
#14.测试autosar.api.getSimulinkMapping->getModelicaMapping
#15.测试getInternalDataPackaging()
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
pkgSetting1=getInternalDataPackaging(slMap)
=#

#=
#16.测试setInternalDataPackaging()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
setInternalDataPackaging(slMap,"PrivateStructure")
=#

#=
#17.测试setDataDefaults()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
setDataDefaults(slMap,"InportsOutports","EndToEndProtectionMethod","TransformerError")
=#

#=
#18.测试getDataDefaults()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
res=getDataDefaults(slMap,"InportsOutports","EndToEndProtectionMethod")
println(res)
=#

#=
#19.测试getFunction()函数
model="autosar_swc"
slMap=autosar.api.getModelicaMapping(model)
#arRunnableName=getFunction(slMap,"DataDictionary")
#println(arRunnableName)
#arProps=autosar.api.getAUTOSARProperties(model)
#addPackageableElement(arProps,"SwAddrMethod","/Company/Powertrain/DataTypes/SwAddrMethods","myCODE","SectionType","Code")
#swAddrPaths=find(arProps,[],"SwAddrMethod","PathType","FullyQualified","SectionType","Code")
#println(swAddrPaths)
#addPackageableElement(arProps,"SwAddrMethod","/Company/Powertrain/DataTypes/SwAddrMethods","myVAR","SectionType","Var")
#swAddrPaths=find(arProps,[],"SwAddrMethod","PathType","FullyQualified","SectionType","Var")
#println(swAddrPaths)
arRunnableName,arRUnnableSwAddrMethod,arInternalDataSwAddrMethod=getFunction(slMap,"runnableEntity3")
=#

#=
#20.测试mapFunction()函数
model="autosar_swc"
slMap=autosar.api.getModelicaMapping(model)
#mapFunction(slMap,"DataDictionary","Runnable_Init")
#arRunnableName=getFunction(slMap,"DataDictionary")
arProps=autosar.api.getAUTOSARProperties(model)
addPackageableElement(arProps,"SwAddrMethod","/Company/Powertrain/DataTypes/SwAddrMethods","myCODE","SectionType","Code")
swAddrPaths=find(arProps,[],"SwAddrMethod","PathType","FullyQualified","SectionType","Code")
println(swAddrPaths)
addPackageableElement(arProps,"SwAddrMethod","/Company/Powertrain/DataTypes/SwAddrMethods","myVAR","SectionType","Var")
swAddrPaths=find(arProps,[],"SwAddrMethod","PathType","FullyQualified","SectionType","Var")
println(swAddrPaths)
res=mapFunction(slMap,"runnableEntity","Runnable_1s","SwAddrMethod","myCODE","SwAddrMethodForInternalData","myVAR")
#arRunnableName,arRUnnableSwAddrMethod,arInternalDataSwAddrMethod=getFunction(slMap,"runnableEntity3")
=#

#=
#21.测试getInport()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
arPortName,arDataElementName,arDataAccessMode=getInport(slMap,"RPORT_DE1")
=#

#=
#22. 测试mapInport()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
mapInport(slMap,"RPORT_DE1","RPort","DE1","ExplicitReceive")
=#

#=
#23.测试getOutport()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
arPortName,arDataElementName,arDataAccessMode=getOutport(slMap,"PPort_DE1")
=#

#=
#24. 测试mapOutport()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
mapOutport(slMap,"PPort_DE1","PPort","DE1","ExplicitSend")
=#

#=
#25.测试getDataTransfer()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
arIrvName,arDataAccessMode=getDataTransfer(slMap,"irv4")
=#

#=
#26.测试setDataTransfer()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
setDataTransfer(slMap,"irv4","IRV4","Explicit")
=#

#=
#27.测试mapState()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
mapState(slMap,"Swc_Expfcns.runnable2_subsystem","discreteTimeIntegrator","ArTypedPerInstanceMemory","SwCalibrationAccess","ReadWrite")
=#

#=
#28.测试getState()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
arMappedTo=getState(slMap,"Swc_Expfcns.runnable2_subsystem","discreteTimeIntegrator")
println(arMappedTo)
arValue=getState(slMap,"Swc_Expfcns.runnable2_subsystem","discreteTimeIntegrator","SwCalibrationAccess")
println(arValue)
=#

#=
#29.测试mapParameter()函数
#前置：在Modelica中定义好参数，并且由cpp进行了XML部分的解析和配置
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
mapParameter(slMap,"K","SharedParameter")
mapParameter(slMap,"INC","ConstantMemory","SwCalibrationAccess","ReadOnly")
=#

#=
#30.测试getParameter()函数
#前置：在Modelica中定义好参数，并且由cpp进行了XML部分的解析和配置
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
arMappedTo = getParameter(slMap,"K")
println(arMappedTo)
arValue = getParameter(slMap,"K","SwCalibrationAccess")
println(arValue)
arMappedTo = getParameter(slMap,"INC")
println(arMappedTo)
arValue = getParameter(slMap,"INC","SwCalibrationAccess")
println(arValue)
=#

#=
#31.测试addSignal()函数
#对本函数进行了改变，将slPortHandle改成了输出端口的路径
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
addSignal(slMap,"Swc_Expfcns/runnable1_subsystem/adder")
=#

#=
#32.测试removeSignal()函数
#对本函数进行了改变，将slPortHandle改成了输出端口的路径
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
addSignal(slMap,"Swc_Expfcns/runnable1_subsystem/adder")
removeSignal(slMap,"Swc_Expfcns/runnable1_subsystem/adder")
=#

#33.测试getSignal()函数
#对本函数进行了改变，将slPortHandle改成了输出端口的路径
#model="Swc_Expfcns"
#slMap=autosar.api.getModelicaMapping(model)
#arMappedTo=getSignal(slMap,"Swc_Expfcns/runnable1_subsystem/adder")
#println(arMappedTo)
#arValue=getSignal(slMap,"Swc_Expfcns/runnable1_subsystem/adder","SwCalibrationAccess")
#println(arValue)

#=
#34.测试setSignal()函数
#对本函数进行了改变，将slPortHandle改成了输出端口的路径
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
mapSignal(slMap,"Swc_Expfcns/runnable1_subsystem/adder","StaticMemeory")
mapSignal(slMap,"Swc_Expfcns/runnable1_subsystem/adder","StaticMemeory","SwCalibrationAccess","ReadWrite")
=#

#=
#35.测试getDataStore()函数
#需要在Modelica和Cpp端新增DataStoreMemory模块
#把hBlock换成moPath，即某Modelica模块的路径
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
arMappedTo=getDataStore(slMap,"Swc_Expfcns/DataStoreMemeory")
println(arMappedTo)
arNvram=getDataStore(slMap,"Swc_Expfcns/DataStoreMemeory","NeedsNVRAMAccess")
println(arNvram)
=#

#=
#36.测试mapDataStore()函数
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
mapDataStore(slMap,"Swc_Expfcns/DataStoreMemeory","ArTypedPerInstanceMemory","NeedsNVRAMAccess","true")
=#

#=
#37.测试getFunctionCaller()函数
#需要modelica和cpp端提供最新的支持
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
arPortName,arOperationName=getFunctionCaller(slMap,"readData")
println(arPortName)
println(arOperationName)
=#
#

#=
#38.测试mapFunctionCaller()函数
#需要modelica和cpp端提供最新的支持
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
mapFunctionCaller(slMap,"readData","cPort","readData")
=#

#=
#39.测试autosar.api.delete()函数
model="Swc_Expfcns"
autosar.api.delete(model)
=#

#=
#40.测试updataModel()函数
ar=arxml.importer("I:\\testM\\testGenerate\\autosar_swc_expfcns.arxml")
updateModel(ar,"Swc_Expfcns")
=#

#=
#41.测试updataAUTOSARProperties()函数
modelName="Swc_Expfcns"
ar=arxml.importer("I:\\testM\\ARXMLS\\test_datatype.arxml")
#updateAUTOSARProperties(ar,modelName)
#updateAUTOSARProperties(ar,modelName,"RootPath",["/DataTypes/SwAddrMethods/CONST"])
#updateAUTOSARProperties(ar,modelName,"ReadOnly",false)
updateAUTOSARProperties(ar,modelName,"Package",["/DataTypes/SwAddrMethods"])
=#


#=
#42.测试autosar.api.create()函数
modelPath="C:\\Users\\ASUS\\Desktop\\test\\M2\\Examples\\Swc_Expfcns_Example.mo"
autosar.api.openExample(modelPath)
modelName="Swc_Expfcns"
autosar.api.create(modelName)
=#

#=
#43. 测试createEnumeration()函数,此函数查看mo文件前后的变化
cd("C:\\Users\\ASUS\\Desktop\\test\\M2\\Examples")
model="Swc_Expfcns"
arProps=autosar.api.getAUTOSARProperties(model)
createEnumeration(arProps,"myEnum","/AUTOSAR_PlatformTypes/ApplicationDataTypes/MyAppType")
=#

#=
#44.测试createNumericType()函数,此函数查看mo文件前后的变化
cd("C:\\Users\\ASUS\\Desktop\\test\\M2\\Examples")
model="Swc_Expfcns"
arProps=autosar.api.getAUTOSARProperties(model)
createNumericType(arProps,"myDataType","/AUTOSAR_PlatformTypes/ImplementationDataTypes/uint32")
=#

#=
#45. 测试createComponentAsModel()函数
cd("C:\\Users\\ASUS\\Desktop\\test")
#cd("I:\\testM\\ARXMLS")
ar=arxml.importer("I:\\testM\\ARXMLS\\autosar_swc.arxml")
createComponentAsModel(ar,"test12")
=#

#=
#46. 测试createCompositionAsModel()函数
cd("C:\\Users\\ASUS\\Desktop\\test")
ar=arxml.importer("I:\\testM\\ARXMLS\\ThrottlePositionControlComposition.arxml")
createCompositionAsModel(ar,"testComposition")
=#



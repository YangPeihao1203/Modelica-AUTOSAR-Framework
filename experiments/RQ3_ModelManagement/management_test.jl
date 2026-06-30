using JuliaAutosarFunctions
model="Swc_Expfcns"
slMap=autosar.api.getModelicaMapping(model)
arRunnableName_Init_map=getFunction(slMap,"DataDictionary")
arRunnableName_1_map=getFunction(slMap,"runnable1_subsystem")

mapFunction(slMap,"DataDictionary","Runnable_Init")
mapFunction(slMap,"runnable1_subsystem","Runnable1")

arRunnableName_Init_map=getFunction(slMap,"DataDictionary")
arRunnableName_1_map=getFunction(slMap,"runnable1_subsystem")

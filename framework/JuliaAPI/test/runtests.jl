using Test
using JuliaAutosarFunctions
using PyCall

@testset "ARXML" begin
    ar = arxml.importer("I:\\testM\\testGenerate\\autosar_swc_expfcns.arxml")
    names=getComponentNames(ar)
    @test ar.arxmlPath=="I:\\testM\\testGenerate\\autosar_swc_expfcns.arxml" 
    @test names==["pkg/swc/ASWC"]
end

@testset "modelicaModel" begin
    isOverFlowd=overflowed("test")
    @test isOverFlowd==false
end

@testset "xmlConfig" begin
    res_validate=autosar.api.validateModel("Swc_Expfcns")
    @test res_validate !== nothing

    using JuliaAutosarFunctions:get
    model="Swc_Expfcns"
    arProps=autosar.api.getAUTOSARProperties(model)
    isService=get(arProps,"Interface1","IsService")
    elements=get(arProps,"Interface1","DataElements")
    @test isService!==nothing
end


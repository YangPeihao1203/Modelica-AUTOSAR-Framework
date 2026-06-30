#path = ccall(:getenv, Cstring, (Cstring,), "PATH")
#unsafe_string(path)
#ENV["LD_LIBRARY_PATH"] = "/path/to/your/Qt/libs"
# ENV["PATH"] *= ";D:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\include"
# ENV["PATH"] *= ";D:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\include\\QtCore"
# ENV["PATH"] *= ";D:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\include\\QtGui"
# ENV["PATH"] *= ";D:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\include\\QtANGLE"
# ENV["PATH"] *= ";D:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\include\\QtWidgets"
# ENV["PATH"] *= ";D:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\lib"
# ENV["PATH"] *= ";D:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\plugins\\platforms"
# D:\Qt\Qt5.14.2\5.14.2\msvc2017_64\include
# D:\Qt\Qt5.14.2\5.14.2\msvc2017_64\include\QtCore
# D:\Qt\Qt5.14.2\5.14.2\msvc2017_64\include\QtGui
# D:\Qt\Qt5.14.2\5.14.2\msvc2017_64\include\QtANGLE
# D:\Qt\Qt5.14.2\5.14.2\msvc2017_64\include\QtWidgets
# D:\Qt\Qt5.14.2\5.14.2\msvc2017_64\lib
#using QtBase
#ENV["QT_PLUGIN_PATH"] = ENV["QT_JULIA"]
ENV["QT_PLUGIN_PATH"] = "D:\\Qt\\Qt5.14.2\\5.14.2\\msvc2017_64\\plugins"
using Libdl
#using 
#qapp = QtBase.init()
# 加载dll
#lib_path = "I:\\testM\\dll\\Project1\\x64\\Release\\Project1.dll" #动态库路径
#lib_path="D:\\Program Files\\MWORKS SDK 2023b(vs2017)\\bin\\win_msvc2017x64\\Release\\Project1.dll"
#lib_path="D:\\Program Files\\MWORKS SDK 2023b(vs2017)\\bin\\win_msvc2017x64\\Release\\AUTOSARBlocksetPlugin.dll"

lib_path="D:\\Program Files\\MWORKS\\Sysplorer 2023b\\Bin64\\AUTOSARBlocksetPlugin.dll"
#lib_path = "sum\\Project1.dll" #动态库路径
#lib_path="I:\\testM\\dll\\AUTOSARBlockset\\AUTOSARBlocksetPlugin.dll"
#lib_path="autosar\\AUTOSARBlocksetPlugin.dll"
lib = Libdl.dlopen(lib_path)

# 获取符号
#CreateObj = Libdl.dlsym(lib, :CreateObj)
#DeleteObj = Libdl.dlsym(lib, :DeleteObj)
#FillArray = Libdl.dlsym(lib, :FillArray)
#testXMLObj = Libdl.dlsym(lib,:testXML)
#helloWorld=Libdl.dlsym(lib,:helloWorld)


open_dictionary_ui=Libdl.dlsym(lib,:open_dictionary_ui)

res_dictionary_ui=@ccall $open_dictionary_ui("C:\\Users\\ASUS\\Desktop\\test\\M2\\Examples\\autosar_swc_Example.mo"::Cstring)::Cstring
res_dictionary_ui_string=unsafe_string(res_dictionary_ui)



#C:/Users/ASUS/Desktop/test/M2/Examples/autosar_swc_Example.mo
#=
testHelloWorld=@ccall $helloWorld()::Cstring
res_testHelloWorld=unsafe_string(testHelloWorld)
test_res=unsafe_string(testHelloWorld)



testXML_res=@ccall $testXMLObj()::Cstring
julia_str = unsafe_string(testXML_res)
#println("C String: ", julia_str)
=#
#testQtObj=Libdl.dlsym(lib, :testQt)
#@ccall $testQtObj()::Cvoid

#=
testMworksObj=Libdl.dlsym(lib,:testMworks)
testMworks_res=@ccall $testMworksObj("C:\\Users\\ASUS\\Desktop\\M\\M2\\Examples\\autosar_swc.mo"::Cstring)::Cstring
julia_mworks_str= unsafe_string(testMworks_res)
println("sdk String:", julia_mworks_str)
=#

#=
# 创建对象指针
pobj = @ccall $CreateObj()::Ptr{Cvoid}

# 填充数组
len = 5
parr = @ccall $FillArray(pobj::Ptr{Cvoid}, len::Cint, 3.5::Cdouble)::Ptr{Cdouble}
arr = [unsafe_load(parr, i) for i = 1:len]
=#
#=
5-element Vector{Float64}:
 3.5
 3.5
 3.5
 3.5
 3.5
=#
#=
# 销毁对象
@ccall $DeleteObj(Ref(pobj)::Ptr{Ptr{Cvoid}})::Cvoid
pobj = C_NULL

# 关闭dll
Libdl.dlclose(lib)
print("yes")
=#
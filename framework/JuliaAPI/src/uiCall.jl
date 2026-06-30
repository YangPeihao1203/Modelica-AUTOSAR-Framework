# 设置环境变量
#qt_path= ENV["QT_JULIA"]

#=
using Libdl
sysplorer_path=ENV["SysplorerBin"]
lib_path=string(sysplorer_path,"\\AUTOSARBlocksetPlugin.dll")
println(lib_path)
# 加载DLL
#lib_path = "D:\\Program Files\\MWORKS SDK 2023b(vs2017)\\bin\\win_msvc2017x64\\Release\\AUTOSARBlocksetPlugin.dll"
lib = Libdl.dlopen(lib_path)
if lib == C_NULL
    error("Failed to load DLL from path: $lib_path")
end
# 获取DLL中的函数指针
open_dictionary_ui = Libdl.dlsym(lib, :open_dictionary_ui)
if open_dictionary_ui == C_NULL
    error("Failed to load symbol :open_dictionary_ui.")
end
close_dictionary_ui = Libdl.dlsym(lib, :close_dictionary_ui)
=#
using Libdl
# 定义一个函数来调用打开DLL函数并返回结果
function autosar_ui_launch(filepath::String)
    #global qt_path
    #print(qt_path)
    #global ENV
    #["QT_PLUGIN_PATH"] = ENV["QT_JULIA"]
    #println("hello")
    #println(ENV["QT_PLUGIN_PATH"])
    sysplorer_path=ENV["SysplorerBin"]
    lib_path=string(sysplorer_path,"\\AUTOSARBlocksetPlugin.dll")
    lib = Libdl.dlopen(lib_path)
    if lib == C_NULL
        error("Failed to load DLL from path: $lib_path")
    end
    # 获取DLL中的函数指针
    open_dictionary_ui = Libdl.dlsym(lib, :open_dictionary_ui)
    if open_dictionary_ui == C_NULL
        error("Failed to load symbol :open_dictionary_ui.")
    end
    #println("test1")
    test="C:\\Users\\ASUS\\Documents\\MWORKS\\autosar_swc_test.mo"
    res_dictionary_ui=@ccall $open_dictionary_ui(test::Cstring)::Ptr{Cchar}
    if res_dictionary_ui == C_NULL
        error("Failed to open dictionary UI; returned NULL pointer.")
    end
    return res_dictionary_ui
end
#autosar_ui_launch("C:\\Users\\ASUS\\Documents\\MWORKS\\autosar_swc_test.mo")
# 定义一个函数来调用打开DLL函数并返回结果
function autosar_ui_close(filepath::String)

end


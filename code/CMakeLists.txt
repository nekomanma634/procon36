# cmake_minimum_required(VERSION 3.10)

# project(LibraryExample CXX)

# set(CMAKE_CXX_STANDARD 20)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)

# if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
#     # ソースコードをUTF-8として読み込むようコンパイラに指示
#     add_compile_options("-finput-charset=utf-8")
    
#     # 実行ファイル内の文字列リテラルをUTF-8として埋め込む
#     add_compile_options("-fexec-charset=utf-8")
# endif()

# # ヘッダファイルがあるディレクトリを指定
# include_directories(include)

# # lib/ ディレクトリ内のすべての.cppファイルを検索し、LIBSOURCE_FILES変数に格納
# file(GLOB LIBSOURCE_FILES "src/function/*.cpp")

# # 静的ライブラリの定義add_libraryにLIBSOURCE_FILES変数を渡す
# add_library(MyLib STATIC ${LIBSOURCE_FILES})

# # main.cpp から実行ファイル「App」を定義
# add_executable(App src/main.cpp)

# # 実行ファイル「App」に、ライブラリ「MyLib」をリンク
# target_link_libraries(MyLib PRIVATE Iphlpapi)
# target_link_libraries(App PRIVATE MyLib)

# if(WIN32)
#     target_link_libraries(App PUBLIC ws2_32)
# endif()





# GPUで行う場合は下でビルドする
# コンソールは
# x64 Native Tools Command Prompt for VS 2022
# を使用する
# 以下を実行する





# CUDAのサポートが充実している3.18以上を推奨します
cmake_minimum_required(VERSION 3.18)

# LANGUAGESキーワードで、C++とCUDAを使用することを明示的に宣言します
project(LibraryExample LANGUAGES CXX CUDA)

# CUDAToolkitを明示的に検索します
find_package(CUDAToolkit REQUIRED)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options("-finput-charset=utf-8")
    add_compile_options("-fexec-charset=utf-8")
endif()

# ヘッダファイルがあるディレクトリを指定
include_directories(include)

# --- ライブラリ (CPUコード) ---
file(GLOB LIBSOURCE_FILES "src/function/*.cpp")
add_library(MyLib STATIC ${LIBSOURCE_FILES})

# MyLib内の.cppファイルがcuda_runtime.hをインクルードできるようにします
target_include_directories(MyLib PRIVATE ${CUDAToolkit_INCLUDE_DIRS})
target_link_libraries(MyLib PRIVATE Iphlpapi)


# --- 実行ファイル (CPU + GPUコード) ---
file(GLOB CUDA_SOURCES "src/function/gpu/*.cu")
add_executable(App src/main.cpp ${CUDA_SOURCES})
set(CMAKE_CUDA_ARCHITECTURES 75)

# Appのターゲットプロパティをまとめて設定します
target_include_directories(App PRIVATE ${CUDAToolkit_INCLUDE_DIRS})
target_link_libraries(App PRIVATE
    MyLib
    ${CUDAToolkit_LIBRARIES}
)

if(WIN32)
    target_link_libraries(App PRIVATE ws2_32)
endif()
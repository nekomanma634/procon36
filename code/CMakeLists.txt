cmake_minimum_required(VERSION 3.10)
project(LibraryExample CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    # ソースコードをUTF-8として読み込むようコンパイラに指示
    add_compile_options("-finput-charset=utf-8")
    
    # 実行ファイル内の文字列リテラルをUTF-8として埋め込む
    add_compile_options("-fexec-charset=utf-8")
endif()

# ヘッダファイルがあるディレクトリを指定
include_directories(include/HPP)

# lib/ ディレクトリ内のすべての.cppファイルを検索し、LIBSOURCE_FILES変数に格納
file(GLOB LIBSOURCE_FILES "src/function/*.cpp")

# 静的ライブラリの定義add_libraryにLIBSOURCE_FILES変数を渡す
add_library(MyLib STATIC ${LIBSOURCE_FILES})

# main.cpp から実行ファイル「App」を定義
add_executable(App src/main.cpp)

# 実行ファイル「App」に、ライブラリ「MyLib」をリンク
target_link_libraries(MyLib PRIVATE Iphlpapi)
target_link_libraries(App PRIVATE MyLib)

if(WIN32)
    target_link_libraries(App PUBLIC ws2_32)
endif()
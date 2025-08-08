cmake_minimum_required(VERSION 3.10)
project(LibraryExample CXX)

# ヘッダファイルがあるディレクトリを指定
include_directories(include)

# lib/ ディレクトリ内のすべての.cppファイルを検索し、LIBSOURCE_FILES変数に格納
file(GLOB LIBSOURCE_FILES "lib/*.cpp")

# 静的ライブラリの定義add_libraryにLIBSOURCE_FILES変数を渡す
add_library(MyLib STATIC ${LIBSOURCE_FILES})

# main.cpp から実行ファイル「App」を定義
add_executable(App src/main.cpp)

# 実行ファイル「App」に、ライブラリ「MyLib」をリンク
target_link_libraries(App PRIVATE MyLib)

if(WIN32)
    add_compile_options("/execution-charset:cp932")
    target_link_libraries(App PUBLIC ws2_32)
endif()
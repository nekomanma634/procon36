# 変更前: cmake_minimum_required(VERSION 3.0 FATAL_ERROR)
cmake_minimum_required(VERSION 3.10 FATAL_ERROR) # 例: 3.10以上を推奨

project(MyActorCriticProject CXX) # プロジェクト名と使用言語 (C++の場合)

# LibTorchを見つけるための設定
# find_package(Torch REQUIRED) の前に、CMAKE_PREFIX_PATH でパスを指定済みなので、
# CMakeはD:/data/Main/libtorch_file/libtorch/share/cmake/Torch/ を探します。
find_package(Torch REQUIRED)
message(STATUS "LibTorch found at: ${TORCH_INSTALL_PREFIX}") # 見つかったパスを表示 (デバッグ用)

# 実行ファイルを作成する
add_executable(my_project src/main.cpp) # プロジェクトの実行ファイル名とソースファイル名
# もし複数のソースファイルがある場合:
# add_executable(my_project main.cpp src/model.cpp src/utils.cpp)

# ターゲット（my_project）にLibTorchのライブラリをリンクする
# LibTorch関連の必要なすべてのライブラリが自動的に含まれます
target_link_libraries(my_project PRIVATE "${TORCH_LIBRARIES}")

# コンパイルオプションの追加 (例: C++17を有効にする)
target_compile_features(my_project PRIVATE cxx_std_17)

# もしLibTorchのC++ APIを使うために特別なインクルードディレクトリが必要なら追加
target_include_directories(my_project PRIVATE ${TORCH_INCLUDE_DIRS})

# ビルド成果物の出力ディレクトリを設定 (任意)
# 通常は build/bin に実行ファイル、build/lib にライブラリが出力されます
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
# set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")
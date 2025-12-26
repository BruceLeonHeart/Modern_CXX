cmake_minimum_required(VERSION 3.10)

project(thread_cpp)
set(CMAKE_CXX_STANDARD 17)
# 设置所有可执行文件（运行时目标）的输出目录
# ${PROJECT_SOURCE_DIR} 指向项目根目录 (包含顶层 CMakeLists.txt 的目录)
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)

add_subdirectory(Basic)
add_subdirectory(Thread)
add_subdirectory(StateMachine)

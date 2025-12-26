project(Thread)

# 设置所有可执行文件（运行时目标）的输出目录
# ${PROJECT_SOURCE_DIR} 指向项目根目录 (包含顶层 CMakeLists.txt 的目录)
# set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${PROJECT_SOURCE_DIR}/bin)

# 使用现代 CMake 的方式查找 C++ 线程库，这是推荐的做法
find_package(Threads REQUIRED)

# 将所有需要编译的可执行文件目标名放入一个列表
set(EXECUTABLE_TARGETS
    async
    atomic_test
    atomic_struct
    basic
    race_condition
    mt_accumulate
    manage
    pass_value
    inner_func
    share_data
)

# 循环遍历列表，为每个目标创建可执行文件并链接线程库
foreach(TARGET ${EXECUTABLE_TARGETS})
    add_executable(${TARGET} src/${TARGET}.cpp)
    # 链接到 Threads::Threads，这是一个可移植的抽象目标
    target_link_libraries(${TARGET} PRIVATE Threads::Threads)
endforeach()
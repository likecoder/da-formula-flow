cmake_minimum_required(VERSION 3.10)
project(expression-engine)

# 设置C++标准
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 添加可执行文件
add_executable(expression-engine main.cpp expression_engine.cpp)

# 链接数学库
target_link_libraries(expression-engine PRIVATE m)

# 设置输出目录
set_target_properties(expression-engine PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# 添加编译选项
if(MSVC)
    target_compile_options(expression-engine PRIVATE /W4)
else()
    target_compile_options(expression-engine PRIVATE -Wall -Wextra -pedantic)
endif()
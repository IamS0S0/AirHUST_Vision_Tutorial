# 1. 指定CMake最低版本要求（根据你的CMake版本填写，例如3.10）
cmake_minimum_required(VERSION 3.10)

# 2. 定义项目名称（可自定义，例如OpenCV_Demo）
project(OpenCV_Demo)

# 3. 查找OpenCV库（自动找到已安装的OpenCV）
find_package(OpenCV REQUIRED)

# 4. 包含OpenCV的头文件目录
include_directories(${OpenCV_INCLUDE_DIRS})

# 5. 定义可执行文件（第一个参数是可执行文件名，第二个是源码文件）
add_executable(OpenCV_Demo main.cpp)

# 6. 将OpenCV库链接到可执行文件
target_link_libraries(OpenCV_Demo ${OpenCV_LIBS})

cmake_minimum_required(VERSION 4.0)
project(minesweeper)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 包含头文件目录
include_directories(include)

# 收集源文件
file(GLOB SOURCES "src/*.cpp")

# 生成可执行文件
add_executable(minesweeper ${SOURCES}
        include/Board.h
        include/Game.h
        include/Input.h
        include/Renderer.h)

# Windows 平台需要链接的库（添加 msimg32 支持 AlphaBlend）
if (WIN32)
    target_link_libraries(minesweeper user32 gdi32 msimg32)  # 新增 msimg32
endif()
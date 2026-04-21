cmake_minimum_required(VERSION 3.10)
project(GL_Practice)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(assimp CONFIG REQUIRED)
# 模型加载库

# 设置 Include 路径
# 复用旧项目依赖
include_directories(
    ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/external/glm
    ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/external/stb
    ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/external/imgui
    ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/third_party/glad/include
    ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/third_party/glfw/include
    ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/third_party/KHR
    ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/third_party/nlohmann
)

# glad 源文件
# 加入 glad 源文件
set(GLAD_SRC ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/third_party/glad/glad.c)

# 查找所有 *.cpp文件
file(GLOB_RECURSE SRC_FILES 
    src/*.cpp
    ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/external/imgui/*.cpp
)

# 资源文件路径挪用？
# file(COPY ${CMAKE_SOURCE_DIR}/media/Shader DESTINATION "${CMAKE_BINARY_DIR}/Debug")
# file(COPY ${CMAKE_SOURCE_DIR}/media/Texture DESTINATION "${CMAKE_BINARY_DIR}/Debug")
# file(COPY ${CMAKE_SOURCE_DIR}/media/Model DESTINATION "${CMAKE_BINARY_DIR}/Debug")

# 生成可执行文件
add_executable(GL_Practice
    ${SRC_FILES}
    ${GLAD_SRC}
)

# 告诉 CMake 在哪里找到 glfw3.lib
target_link_directories(GL_Practice PRIVATE
    ${CMAKE_SOURCE_DIR}/../OpenGL_FinalProject/third_party/glfw/lib
)

# 链接库
target_link_libraries(GL_Practice PRIVATE
    opengl32
    glfw3
    assimp::assimp
)

# MSVC 编码设置
add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")

# 可选：屏蔽一些常见警告
if(MSVC)
    add_compile_options(/wd4244)
endif()
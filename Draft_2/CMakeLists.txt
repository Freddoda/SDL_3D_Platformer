cmake_minimum_required(VERSION 3.10.0)

project(3D LANGUAGES CXX)

add_executable(3D 3d_draft_2.cpp)

find_package(SDL3 REQUIRED)
target_link_libraries(3D PRIVATE SDL3::SDL3)
find_package(SDL3_shadercross REQUIRED)
target_link_libraries(3D PRIVATE SDL3_shadercross::SDL3_shadercross)

add_custom_command(TARGET 3D POST_BUILD
    TARGET 3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/3d_draft_2_vertshader.hlsl"
        "${CMAKE_CURRENT_BINARY_DIR}/3D_vertshader.hlsl"
)

add_custom_command(TARGET 3D POST_BUILD
    TARGET 3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/3d_draft_2_fragshader.hlsl"
        "${CMAKE_CURRENT_BINARY_DIR}/3D_fragshader.hlsl"
)

if(WIN32)
    add_custom_command(TARGET 3D POST_BUILD
    TARGET 3D POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/dxcompiler/dxcompiler.dll"
        "${CMAKE_CURRENT_BINARY_DIR}/dxcompiler.dll"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/dxcompiler/dxil.dll"
        "${CMAKE_CURRENT_BINARY_DIR}/dxil.dll"
    )
endif()

include(CTest)
enable_testing()

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
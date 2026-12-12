cmake_minimum_required(VERSION 3.20)

project(MadGameTemplate_d3d11
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(MadGameTemplate_d3d11 WIN32
    MadGameTemplate_d3d11/src/main.cpp
    MadGameTemplate_d3d11/src/App.cpp
    MadGameTemplate_d3d11/src/Game.cpp
    MadGameTemplate_d3d11/src/Entity.cpp
    MadGameTemplate_d3d11/src/Shared_data.cpp
    MadGameTemplate_d3d11/src/Sprite.cpp
    MadGameTemplate_d3d11/src/DXUtil.cpp
    MadGameTemplate_d3d11/src/Player.cpp
)

set_target_properties(MadGameTemplate_d3d11 PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_SOURCE_DIR}/x64/Debug"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_SOURCE_DIR}/x64/Release"
)

if (MSVC)
    target_compile_options(MadGameTemplate_d3d11 PRIVATE /utf-8)
endif()

target_include_directories(MadGameTemplate_d3d11 PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/MadGameTemplate_d3d11/include
)

target_link_libraries(MadGameTemplate_d3d11 PRIVATE
    d3d11
    dxgi
    d3dcompiler
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "Debug ビルド用の設定を適用")
    target_compile_definitions(MadGameTemplate_d3d11 PRIVATE DEBUG=1)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    message(STATUS "Release ビルド用の設定を適用")
    target_compile_definitions(MadGameTemplate_d3d11 PRIVATE NDEBUG=1)
endif()
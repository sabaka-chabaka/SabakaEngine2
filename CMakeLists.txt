cmake_minimum_required(VERSION 3.28)
project(SabakaEngine VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(MSVC)
    add_compile_options(/std:c++latest)
else()
    set(CMAKE_CXX_STANDARD 26)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
endif()

if(NOT WIN32)
    message(FATAL_ERROR "SabakaEngine requires Windows (Direct3D 11)")
endif()

option(SABAKA_BUILD_EDITOR "Build the editor" ON)
option(SABAKA_BUILD_SANDBOX "Build the sandbox app" ON)
option(SABAKA_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

add_library(SabakaCompileOptions INTERFACE)
add_library(Sabaka::CompileOptions ALIAS SabakaCompileOptions)

target_compile_definitions(SabakaCompileOptions INTERFACE
        UNICODE _UNICODE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
        $<$<CONFIG:Debug>:SABAKA_DEBUG>
        $<$<CONFIG:Release>:SABAKA_RELEASE>
)

if(MSVC)
    target_compile_options(SabakaCompileOptions INTERFACE
            /W4 /permissive- /utf-8 /MP
            $<$<BOOL:${SABAKA_WARNINGS_AS_ERRORS}>:/WX>
    )
else()
    target_compile_options(SabakaCompileOptions INTERFACE
            -Wall -Wextra -Wpedantic
            $<$<BOOL:${SABAKA_WARNINGS_AS_ERRORS}>:-Werror>
    )
endif()

include(FetchContent)

FetchContent_Declare(
        spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG        v1.15.0
)
FetchContent_MakeAvailable(spdlog)

FetchContent_Declare(
        stb
        GIT_REPOSITORY https://github.com/nothings/stb.git
        GIT_TAG master
        GIT_SHALLOW true
)
FetchContent_MakeAvailable(stb)

add_library(SabakaStb INTERFACE)
target_include_directories(SabakaStb SYSTEM INTERFACE ${stb_SOURCE_DIR})

add_subdirectory(Engine/Core)
add_subdirectory(Engine/Renderer)

if(SABAKA_BUILD_EDITOR)
    add_subdirectory(Editor)
endif()

if(SABAKA_BUILD_SANDBOX)
    add_subdirectory(Sandbox)
endif()

add_compile_definitions(FMT_USE_CONSTEVAL=0)
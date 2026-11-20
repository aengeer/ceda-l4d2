cmake_minimum_required(VERSION 3.20)
project(CEDA)

set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20) 
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)
set(POLYHOOK_BUILD_STATIC_RUNTIME OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build static libraries" FORCE)
set(FT_DISABLE_ZLIB ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2 ON CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)


include(FetchContent)

FetchContent_Declare(
    PolyHook_2
    GIT_REPOSITORY https://github.com/stevemk14ebr/polyhook_2_0.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.17.0
    GIT_SHALLOW TRUE
)



FetchContent_Declare(
    freetype
    GIT_REPOSITORY https://github.com/freetype/freetype.git
    GIT_TAG master 
    GIT_SHALLOW TRUE
)

FetchContent_Declare(
    RmlUi
    GIT_REPOSITORY https://github.com/mikke89/RmlUi.git
    GIT_TAG 6.3
    GIT_SHALLOW TRUE 
)


FetchContent_MakeAvailable(freetype)



if(NOT TARGET Freetype::Freetype)
    add_library(Freetype::Freetype ALIAS freetype)
endif()
set(CMAKE_DISABLE_FIND_PACKAGE_Freetype TRUE)


FetchContent_MakeAvailable(PolyHook_2
spdlog
RmlUi
)


if(TARGET spdlog-utests)
    set_target_properties(spdlog-utests PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()
if(TARGET spdlog-utests-static)
    set_target_properties(spdlog-utests-static PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()
if(TARGET spdlog-utests-header-only)
    set_target_properties(spdlog-utests-header-only PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()
if(TARGET spdlog-example)
    set_target_properties(spdlog-example PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()
if(TARGET example)
    set_target_properties(example PROPERTIES EXCLUDE_FROM_ALL TRUE)
endif()

file(GLOB_RECURSE PROJECT_SOURCES "src/*.cpp" "src/*.hpp")

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-Wno-unused-command-line-argument)
endif()

add_library(${PROJECT_NAME} SHARED ${PROJECT_SOURCES})

if(DEFINED ENV{DXSDK_DIR})
    
    file(TO_CMAKE_PATH "$ENV{DXSDK_DIR}" DXSDK_DIR)

    
    target_include_directories(${PROJECT_NAME} PRIVATE "${DXSDK_DIR}/Include")
    target_link_directories(${PROJECT_NAME} PRIVATE "${DXSDK_DIR}/Lib/x86")
else()
    message(FATAL_ERROR "DXSDK_DIR environment variable not found. INSTALL DIRECTX SDK JUNE 2010 RN!!!! .")
endif()

target_link_libraries(${PROJECT_NAME} PUBLIC PolyHook_2
    spdlog
    RmlUi::RmlUi
    freetype    
    d3d9.lib
    d3dx9.lib
    dxguid.lib
)

# target_include_directories(${PROJECT_NAME} PRIVATE 

# ${CMAKE_BINARY_DIR}/debug/_deps/polyhook_2-src
# ${CMAKE_BINARY_DIR}/debug/_deps/polyhook_2-src/zydis/include
# ${CMAKE_BINARY_DIR}/debug/_deps/polyhook_2-src/zydis/dependencies/zycore/include

# ${CMAKE_BINARY_DIR}/release/_deps/polyhook_2-src
# ${CMAKE_BINARY_DIR}/release/_deps/polyhook_2-src/zydis/include
# ${CMAKE_BINARY_DIR}/release/_deps/polyhook_2-src/zydis/dependencies/zycore/include
# )

# if(MSVC)
#     target_compile_options(${PROJECT_NAME} PRIVATE /wd4201)
# elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
#     target_compile_options(${PROJECT_NAME} PRIVATE -Wno-nonstandard-extension)
# endif()







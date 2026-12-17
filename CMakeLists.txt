cmake_minimum_required(VERSION 3.22)

project(cs4212StarterCode
  VERSION 1.0
  LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake/Modules")

option(ENABLE_CPPCHECK "Enable static analysis with cppcheck" OFF)
option(ENABLE_CLANG_TIDY "Enable static analysis with clang-tidy" OFF)

if(ENABLE_CPPCHECK)
  find_program(CPPCHECK cppcheck)
  if(CPPCHECK)
    set(CMAKE_CXX_CPPCHECK
        ${CPPCHECK}
        --suppress=missingInclude
        --enable=all
        --inline-suppr
        --inconclusive
        -i
        ${CMAKE_SOURCE_DIR})
  else()
    message(SEND_ERROR "cppcheck requested but executable not found")
  endif()
endif()

if(ENABLE_CLANG_TIDY)
  find_program(CLANGTIDY clang-tidy-13)
  if(CLANGTIDY)
    set(CMAKE_C_CLANG_TIDY ${CLANGTIDY})
    set(CMAKE_CXX_CLANG_TIDY ${CLANGTIDY})
  else()
    message(SEND_ERROR "clang-tidy could not be located.")
  endif()
endif()

# Should be using at least C++17, but 20 is better, so
# make sure we switch to 20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --------------------------------------------------------------------
# PNG and ZLIB
#
# This macro will attempt to locate the PNG include directories, link directories and libraries. The INCLUDE_DIRECTORIES
# macro adds the resulting include directories to the search path.
# --------------------------------------------------------------------
FIND_PACKAGE(PNG REQUIRED)
if(NOT PNG_FOUND)
  message(STATUS "Could not find the PNG Libraries!")
endif(NOT PNG_FOUND)


Include(FetchContent)

# Catch2
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.0 # or a later release
)
FetchContent_MakeAvailable(Catch2)

# Boost
# Necessary to get Win32 version to work, plus, not a bad idea to link statically for our purposes.
if(WIN32)
  set(Boost_USE_STATIC_LIBS ON)
endif(WIN32)

find_package(Boost REQUIRED COMPONENTS program_options)
if(NOT ${Boost_FOUND})
  message(STATUS "Could not find the Boost Libraries!")
endif()

# --------------------------------------------------------------------
# OpenGL Related Components
# --------------------------------------------------------------------
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

# not using Vulkan at the moment
# find_package(Vulkan)

# Add the src directory to build the library.
add_subdirectory(src)

# Add my renderlib
add_subdirectory(renderlib)

# Give renderlib access to png++ and libpng
target_include_directories(renderlib SYSTEM PUBLIC
    /opt/homebrew/Cellar/png++/0.2.10/include
)

target_link_libraries(renderlib PUBLIC
    PNG::PNG
)


# Create the raytracer executable
add_executable(raytracer
    renderlib/main.cc
)
add_executable(jsonTest 
    renderlib/mainJSON.cc)

add_executable(renderPreview 
    renderlib/preview.cc)

add_executable(CastleRay 
    renderlib/CastleRay.cpp)

add_executable(ObservatoryRay 
    renderlib/ObservatoryRay.cpp)

add_executable(TriangleChallenge 
    renderlib/Triangle_challenge.cc)

add_executable(OpenGLComp
    renderlib/OpenGL_comp.cc
)

find_package(OpenMP REQUIRED)

target_link_libraries(jsonTest PRIVATE
    JSON
    renderlib
    Shapes
    Shader_Light
    Cameras
)

target_link_libraries(OpenGLComp PRIVATE
    JSON
    renderlib
    Shapes
    Shader_Light
    Cameras
)

target_link_libraries(CastleRay PRIVATE 
    renderlib 
    Shapes 
    Shader_Light 
    Cameras
)

target_link_libraries(ObservatoryRay PRIVATE 
    renderlib 
    Shapes 
    Shader_Light 
    Cameras
)

target_link_libraries(TriangleChallenge PRIVATE
    renderlib
    Shapes
    Shader_Light
    Cameras
    OpenMP::OpenMP_CXX
)

find_package(nlohmann_json CONFIG REQUIRED)
target_link_libraries(JSON PUBLIC
    nlohmann_json::nlohmann_json
)

# Link all libraries to the executable
target_link_libraries(raytracer PRIVATE
    OpenMP::OpenMP_CXX
    renderlib
    Shapes
    Shader_Light
    Cameras
)

# Some examples
add_subdirectory(examples)

#
# Renderer code
#
# Create your rendering library here....


#
# OpenGL Example
#
# This builds a simple OpenGL example that you can use to get started with OpenGL.
#
add_subdirectory(OpenGL)
# add_subdirectory(Vulkan)
find_package(Threads REQUIRED)
target_sources(renderPreview PRIVATE renderlib/renderPreview.cpp)

target_link_libraries(renderPreview PRIVATE
    renderlib
    Shapes
    Shader_Light
    Cameras
    opengl_common
    Threads::Threads
)

target_sources(ObservatoryRay PRIVATE renderlib/renderPreview.cpp)
target_link_libraries(ObservatoryRay PRIVATE
    OpenMP::OpenMP_CXX
    opengl_common
    Threads::Threads
)


# This is for JSON files




#
# Unit Tests - by enabling testing with cmake, we can create a target that lets unit tests be run. After re-building
# yourproject with ENABLE_TESTING called, a make target, called test will be enabled. You can then type
#
# make test
#
enable_testing()
add_subdirectory(utests)


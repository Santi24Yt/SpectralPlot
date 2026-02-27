cmake_minimum_required(VERSION 3.10.0)

project(SpectralPlot VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Generate compile commands for clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Enable profiling flags for C and C++ compilers
SET(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -pg -g")
SET(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pg -g")

# Enable profiling flags for the linker (executables and shared libraries)
SET(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -pg")
SET(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -pg")

# Command to fetch external libs
include(FetchContent)

# TODO: Add downloading status messages for all downloads

set(CUSTOMIZE_BUILD ON CACHE BOOL "" FORCE)
set(SUPPORT_FILEFORMAT_OBJ OFF CACHE BOOL "" FORCE)
set(SUPPORT_FILEFORMAT_MTL OFF CACHE BOOL "" FORCE)
set(SUPPORT_FILEFORMAT_IQM OFF CACHE BOOL "" FORCE)
set(SUPPORT_FILEFORMAT_GLTF OFF CACHE BOOL "" FORCE)
set(SUPPORT_FILEFORMAT_VOX OFF CACHE BOOL "" FORCE)
set(SUPPORT_FILEFORMAT_M3D OFF CACHE BOOL "" FORCE)
set(SUPPORT_MESH_GENERATION OFF CACHE BOOL "" FORCE)
set(R3D_SUPPORT_ASSIMP OFF CACHE BOOL "" FORCE)
set(R3D_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(R3D_RAYLIB_VENDORED OFF CACHE BOOL "" FORCE)
set(R3D_ASSIMP_VENDORED ON CACHE BOOL "" FORCE)

# OpenGL ES 3.1
set(PLATFORM "Desktop" CACHE STRING "" FORCE)
if (CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm")
  set(GRAPHICS "GRAPHICS_API_OPENGL_ES2" CACHE STRING "" FORCE)
else()
  set(GRAPHICS "GRAPHICS_API_OPENGL_33" CACHE STRING "" FORCE)
endif()
set(SUPPORT_GL_EXTENSIONS OFF CACHE BOOL "" FORCE)
set(USE_X11 ON CACHE BOOL "" FORCE)

# Download raylib
message(STATUS "Downloading raylib")
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)

message(STATUS "Compiling raylib")
FetchContent_MakeAvailable(raylib)

# Download raylib-cpp
set(RAYLIB_CPP_LOCAL ${CMAKE_SOURCE_DIR}/vendor/raylib-cpp)

if (EXISTS ${RAYLIB_CPP_LOCAL}/CMakeLists.txt)
  message(STATUS "Using local raylib-cpp")
  add_subdirectory(${RAYLIB_CPP_LOCAL} raylib_cpp)
else()
  FetchContent_Declare(
      raylib_cpp
      GIT_REPOSITORY https://github.com/RobLoach/raylib-cpp.git
      GIT_TAG v5.5.0
      SOURCE_DIR ${CMAKE_SOURCE_DIR}/vendor/raylib-cpp
  )
  FetchContent_MakeAvailable(raylib_cpp)
endif()

# Download raylib r3d
message(STATUS "Downloading and configuring r3d...")
FetchContent_Declare(
    r3d
    GIT_REPOSITORY https://github.com/Bigfoot71/r3d.git
    GIT_TAG v0.8
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(r3d)

if(NOT r3d_SOURCE_DIR)
    FetchContent_GetProperties(r3d)
endif()

if(NOT raylib_SOURCE_DIR)
    FetchContent_GetProperties(raylib)
endif()

# Download imgui
set(IMGUI_DIR ${CMAKE_SOURCE_DIR}/vendor/imgui)

if (NOT EXISTS ${IMGUI_DIR}/imgui.cpp)
  FetchContent_Declare(
      imgui
      GIT_REPOSITORY https://github.com/ocornut/imgui.git
      GIT_TAG v1.92.5
      SOURCE_DIR ${CMAKE_SOURCE_DIR}/vendor/imgui
      GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(imgui)
  set(IMGUI_DIR ${imgui_SOURCE_DIR})
else()
  message(STATUS "Using local imgui")
endif()

# Add as library
add_library(imgui STATIC
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
)

# Include all dirs
target_include_directories(imgui PUBLIC
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

# Set 32-bit index in imgconfig.h #define ImDrawIdx unsigned int
target_compile_definitions(imgui PUBLIC
    "ImDrawIdx=unsigned int"
)

# Download rlImgui
set(RLIMGUI_DIR ${CMAKE_SOURCE_DIR}/vendor/rlimgui)

if (NOT EXISTS ${RLIMGUI_DIR}/rlImGui.cpp)
  FetchContent_Declare(
      rlimgui
      GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git
      GIT_TAG main
      SOURCE_DIR ${CMAKE_SOURCE_DIR}/vendor/rlimgui
  )
  FetchContent_MakeAvailable(rlimgui)
  set(RLIMGUI_DIR ${rlimgui_SOURCE_DIR})
else()
  message(STATUS "Using local rlimgui")
endif()

add_library(rlimgui STATIC
    ${RLIMGUI_DIR}/rlImGui.cpp
)

target_include_directories(rlimgui PUBLIC
    ${RLIMGUI_DIR}
)

target_link_libraries(rlimgui PUBLIC
    raylib
    imgui
)

# Download serialcpp
set(SERIAL_CPP_LOCAL ${CMAKE_SOURCE_DIR}/vendor/serial_cpp)

if (EXISTS ${SERIAL_CPP_LOCAL}/CMakeLists.txt)
  message(STATUS "Using local serial_cpp")
  add_subdirectory(${SERIAL_CPP_LOCAL} serial_cpp)
else()
  FetchContent_Declare(
      serial_cpp
      GIT_REPOSITORY https://github.com/gbionics/serial_cpp.git
      GIT_TAG v1.3.4
      SOURCE_DIR ${CMAKE_SOURCE_DIR}/vendor/serial_cpp
  )
  FetchContent_MakeAvailable(serial_cpp)
endif()

# Download implot
set(IMPLOT_DIR ${CMAKE_SOURCE_DIR}/vendor/implot)

if (NOT EXISTS ${IMPLOT_DIR}/implot.cpp)
  FetchContent_Declare(
      implot
      GIT_REPOSITORY https://github.com/epezent/implot.git
      GIT_TAG v0.17
      SOURCE_DIR ${CMAKE_SOURCE_DIR}/vendor/implot
  )
  FetchContent_MakeAvailable(implot)
  set(IMPLOT_DIR ${implot_SOURCE_DIR})
else()
  message(STATUS "Using local implot")
endif()

add_library(implot STATIC
    ${IMPLOT_DIR}/implot.cpp
    ${IMPLOT_DIR}/implot_items.cpp
    ${IMPLOT_DIR}/implot_demo.cpp
)

target_include_directories(implot PUBLIC
    ${IMPLOT_DIR}
)

target_link_libraries(implot PUBLIC
    imgui
)

# Download implot3d
set(IMPLOT3D_DIR ${CMAKE_SOURCE_DIR}/vendor/implot3d)

if (NOT EXISTS ${IMPLOT3D_DIR}/implot3d.cpp)
  FetchContent_Declare(
      implot3d
      GIT_REPOSITORY https://github.com/brenocq/implot3d.git
      GIT_TAG v0.3
      SOURCE_DIR ${CMAKE_SOURCE_DIR}/vendor/implot3d
  )
  FetchContent_MakeAvailable(implot3d)
  set(IMPLOT3D_DIR ${implot3d_SOURCE_DIR})
else()
  message(STATUS "Using local implot3d")
endif()

add_library(implot3d STATIC
    ${IMPLOT3D_DIR}/implot3d.cpp
    ${IMPLOT3D_DIR}/implot3d_items.cpp
    ${IMPLOT3D_DIR}/implot3d_demo.cpp
    ${IMPLOT3D_DIR}/implot3d_meshes.cpp
)

target_include_directories(implot3d PUBLIC
    ${IMPLOT3D_DIR}
)

target_link_libraries(implot3d PUBLIC
    imgui
)


file(GLOB_RECURSE CYUI_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/libs/cyUI/*.cpp )

add_library(cyUI STATIC
  ${CYUI_SOURCES}
)
target_include_directories(cyUI PUBLIC
  ${CMAKE_SOURCE_DIR}/libs/cyUI/
  ${r3d_SOURCE_DIR}/include
  ${raylib_SOURCE_DIR}/include
)
target_link_libraries(cyUI PUBLIC
    raylib
    raylib_cpp
    imgui
    serial_cpp::serial_cpp
    implot
    implot3d
    rlimgui
    r3d
)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/*.cpp )

# Generate executable
add_executable(SpectralPlot ${SOURCES})

# Link all libraries
target_link_libraries(${PROJECT_NAME} PUBLIC
    raylib
    raylib_cpp
    imgui
    rlimgui
    cyUI
)

add_custom_command(TARGET SpectralPlot POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory_if_different
    ${CMAKE_SOURCE_DIR}/resources
    ${CMAKE_BINARY_DIR}/resources
    COMMENT "Copying resources"
)

# Copy compile commands to root dir
if (CMAKE_EXPORT_COMPILE_COMMANDS)
    add_custom_command(
        OUTPUT ${CMAKE_SOURCE_DIR}/compile_commands.json
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${CMAKE_BINARY_DIR}/compile_commands.json
            ${CMAKE_SOURCE_DIR}/compile_commands.json
        DEPENDS ${CMAKE_BINARY_DIR}/compile_commands.json
    )

    add_custom_target(sync_compile_commands ALL
        DEPENDS ${CMAKE_SOURCE_DIR}/compile_commands.json
    )
endif()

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

# Download raylib
message(STATUS "Downloading raylib")
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG master
    GIT_SHALLOW TRUE
)

# OpenGL ES 3.1
# if (CMAKE_SYSTEM_PROCESSOR MATCHES "aarch64|arm")
  set(PLATFORM "Desktop" CACHE STRING "" FORCE)
  set(GRAPHICS "GRAPHICS_API_OPENGL_ES2" CACHE STRING "" FORCE)
  set(SUPPORT_GL_EXTENSIONS OFF CACHE BOOL "" FORCE)

  set(USE_X11 ON CACHE BOOL "" FORCE)
# endif()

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
      GIT_TAG master
      SOURCE_DIR ${CMAKE_SOURCE_DIR}/vendor/raylib-cpp
  )
  FetchContent_MakeAvailable(raylib_cpp)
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

# include(FindGLUT)

# find_package(GLUT REQUIRED)

# if (${GLUT_FOUND})
#     message(STATUS "GLUT Found")
# endif()

# include_directories( ${GLUT_INCLUDE_DIRS} )

# link_libraries( ${GLUT_LIBRARIES} )

# message(STATUS "GLUT inc: ${GLUT_INCLUDE_DIRS}")
# message(STATUS "GLUT lib: ${GLUT_LIBRARIES}")


# Download mathgl
set(MATHGL_DIR ${CMAKE_SOURCE_DIR}/vendor/mathgl)
set(MATHGL_BUILD_DIR ${CMAKE_BINARY_DIR}/vendor/mathgl)

set(enable-qt OFF CACHE BOOL "" FORCE)
set(enable-glut ON)
set(enable-glut ON CACHE BOOL "" FORCE)
set(enable-openmp OFF CACHE BOOL "" FORCE)
set(MGL_USE_LIBINTL OFF)
set(USE_GETTEXT OFF)
set(MGL_USE_LIBINTL OFF CACHE BOOL "" FORCE)
set(USE_GETTEXT OFF CACHE BOOL "" FORCE)

file(READ ${MATHGL_DIR}/CMakeLists.txt MGL_CMAKE)
string(REPLACE "add_subdirectory( examples )" "" MGL_CMAKE "${MGL_CMAKE}")
file(WRITE ${MATHGL_DIR}/CMakeLists.txt "${MGL_CMAKE}")

message(STATUS "MGL_USE_LIBINTL = ${MGL_USE_LIBINTL}")
message(STATUS "USE_GETTEXT = ${USE_GETTEXT}")

# get_property(allTargets DIRECTORY ${MATHGL_DIR} PROPERTY BUILDSYSTEM_TARGETS)
# message(STATUS "MathGL targets: ${allTargets}")

# set_target_properties(mgl_translations PROPERTIES
#   EXCLUDE_FROM_ALL TRUE
#   EXCLUDE_FROM_DEFAULT_BUILD TRUE
# )

add_subdirectory(${MATHGL_DIR})

# if (NOT EXISTS ${MATHGL_DIR}/src/base.cpp)
#   set(FETCHCONTENT_QUIET FALSE)
#   message(STATUS "Downloading mathgl")
#   set(enable-qt OFF CACHE BOOL "" FORCE)
#   # set(enable-glut OFF CACHE BOOL "" FORCE)
#   # set(enable-openmp OFF CACHE BOOL "" FORCE)
#   set(MGL_USE_LIBINTL OFF)
#   set(USE_GETTEXT OFF)
#   set(MGL_USE_LIBINTL OFF CACHE BOOL "" FORCE)
#   set(USE_GETTEXT OFF CACHE BOOL "" FORCE)
#   FetchContent_Declare(
#       mathgl
#       URL https://pilotfiber.dl.sourceforge.net/project/mathgl/mathgl/mathgl%208.0/mathgl-8.0.3.tar.gz?viasf=1
#       URL_HASH SHA1=b08cdf5aaa195f9113f84c6d858a76430cd7f4da
#       SOURCE_DIR ${CMAKE_SOURCE_DIR}/vendor/mathgl
#       DOWNLOAD_EXTRACT_TIMESTAMP TRUE
#   )
#   FetchContent_GetProperties(mathgl)
#   if(NOT mathgl_POPULATED)
#       FetchContent_Populate(mathgl)
#       file(READ ${mathgl_SOURCE_DIR}/CMakeLists.txt MGL_CMAKE)
#       string(REPLACE "add_subdirectory( examples )" "" MGL_CMAKE "${MGL_CMAKE}")
#       file(WRITE ${mathgl_SOURCE_DIR}/CMakeLists.txt "${MGL_CMAKE}")
#   endif()
#   message(STATUS "MGL_USE_LIBINTL = ${MGL_USE_LIBINTL}")
#   message(STATUS "USE_GETTEXT = ${USE_GETTEXT}")
#   add_subdirectory(${mathgl_SOURCE_DIR} ${mathgl_BINARY_DIR})
#   if(TARGET mgl_translations)
#     set_target_properties(mgl_translations PROPERTIES
#         EXCLUDE_FROM_ALL TRUE
#         EXCLUDE_FROM_DEFAULT_BUILD TRUE
#     )
#   endif()
#   get_property(allTargets DIRECTORY ${mathgl_SOURCE_DIR} PROPERTY BUILDSYSTEM_TARGETS)
#   message(STATUS "MathGL targets: ${allTargets}")
#   set(MATHGL_DIR ${mathgl_SOURCE_DIR})
#   # set(FETCHCONTENT_QUIET TRUE)
# else()
#   message(STATUS "Using local mathgl")
# endif()

include_directories(${MATHGL_BUILD_DIR}/include)
include_directories(${MATHGL_DIR}/include)

file(GLOB_RECURSE CYUI_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/libs/cyUI/*.cpp )

add_library(cyUI STATIC
  ${CYUI_SOURCES}
)
target_include_directories(cyUI PUBLIC
  ${CMAKE_SOURCE_DIR}/libs/cyUI/
)
target_link_libraries(cyUI PUBLIC
    raylib
    raylib_cpp
    imgui
    serial_cpp::serial_cpp
    implot
    implot3d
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
    mgl
    mgl-glut
    cyUI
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

# Based on: https://github.com/RezeScarlet/CMake-Raylib-cpp-ImGui-Template

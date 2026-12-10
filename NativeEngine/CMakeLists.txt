cmake_minimum_required(VERSION 3.24)
project(FrankfurtLife LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib GIT_REPOSITORY https://github.com/raysan5/raylib.git GIT_TAG 5.5)
FetchContent_MakeAvailable(raylib)
add_executable(FrankfurtLife src/main.cpp)
target_include_directories(FrankfurtLife PRIVATE include)
target_link_libraries(FrankfurtLife PRIVATE raylib)

# Bundle runtime glTF models beside the executable for a standalone folder build.
add_custom_command(TARGET FrankfurtLife POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          "${CMAKE_CURRENT_SOURCE_DIR}/assets"
          "$<TARGET_FILE_DIR:FrankfurtLife>/assets")
if(WIN32)
  target_link_libraries(FrankfurtLife PRIVATE winmm)
endif()

if(MSVC)
  target_compile_options(FrankfurtLife PRIVATE $<$<CONFIG:Release>:/O2> $<$<CONFIG:Release>:/Ob2> $<$<CONFIG:Release>:/DNDEBUG>)
else()
  target_compile_options(FrankfurtLife PRIVATE $<$<CONFIG:Release>:-O3> $<$<CONFIG:Release>:-DNDEBUG>)
endif()

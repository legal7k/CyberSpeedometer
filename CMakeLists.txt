cmake_minimum_required(VERSION 3.21)
project(CyberSpeedometer CXX)
set(VICEHOOK_SDK "" CACHE PATH "Path to the ViceHook SDK")
if(NOT EXISTS "${VICEHOOK_SDK}/lib/ViceHook.lib")
  message(FATAL_ERROR "Set VICEHOOK_SDK to your local SDK folder")
endif()
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")
add_library(CyberSpeedometer SHARED src/dash.cpp)
set_target_properties(CyberSpeedometer PROPERTIES SUFFIX ".asi")
target_include_directories(CyberSpeedometer PRIVATE "${VICEHOOK_SDK}/inc")
target_link_libraries(CyberSpeedometer PRIVATE "${VICEHOOK_SDK}/lib/ViceHook.lib" user32 bcrypt)
target_compile_definitions(CyberSpeedometer PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS)
target_compile_options(CyberSpeedometer PRIVATE /Gy /utf-8)
target_link_options(CyberSpeedometer PRIVATE /OPT:REF)
add_executable(Checks src/check.cpp)






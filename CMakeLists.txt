cmake_minimum_required(VERSION 3.16)
project(lab3_ccd)

set(CMAKE_CXX_STANDARD 17)

set(SFML_DIR "C:/sfml/SFML-2.6.1-windows-vc17-64-bit/SFML-2.6.1/lib/cmake/SFML")
set(SFML_STATIC_LIBRARIES TRUE)
find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

add_executable(lab3_ccd main.cpp)
target_link_libraries(lab3_ccd sfml-graphics sfml-window sfml-system)

if(MSVC)
    target_compile_options(lab3_ccd PRIVATE /utf-8)
endif()

add_executable(lab3_sandbox sandbox.cpp)
target_link_libraries(lab3_sandbox sfml-graphics sfml-window sfml-system)
if(MSVC)
    target_compile_options(lab3_sandbox PRIVATE /utf-8)
endif()

add_executable(lab3_stack stack.cpp)
target_link_libraries(lab3_stack sfml-graphics sfml-window sfml-system)
if(MSVC)
    target_compile_options(lab3_stack PRIVATE /utf-8)
endif()
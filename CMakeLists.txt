cmake_minimum_required(VERSION 3.10)
set(APP_NAME "SecCompDemo")
project(${APP_NAME} VERSION 1.0.0 LANGUAGES CXX)
add_executable(SecCompDemo main.cpp)
target_link_libraries(SecCompDemo  seccomp)


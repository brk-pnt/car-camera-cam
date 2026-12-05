# This file was automatically generated for projects
# without default 'CMakeLists.txt' file.

if(NOT DEFINED APP_DIR)
    set(APP_DIR src)
endif()
FILE(GLOB_RECURSE app_sources ${CMAKE_SOURCE_DIR}/${APP_DIR}/*.*)

idf_component_register(SRCS ${app_sources})

cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(AudioOffsetCalculator VERSION 1.1.7)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)
add_library(${PROJECT_NAME} SHARED ${SOURCES})

if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable to point to Geode")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

setup_geode_mod(${PROJECT_NAME})

set(EMERALD_ADD_UIBUILDER ON)
set(EMERALD_SKIP_ALL ON)
CPMAddPackage("gh:kingminer7/emerald#main")

target_link_libraries(${PROJECT_NAME} Emerald)
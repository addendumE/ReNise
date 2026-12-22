cmake_minimum_required(VERSION 3.4.3)
# cmake ../source/ -DLVGL_DIR=/home/maurizio/repos/alwinner_D1/package/gui/littlevgl-8/lvgl  -DUSE_SDL=1
# cmake ../source/ -DLVGL_DIR=/home/maurizio/Develop/alwinner_D1s/package/gui/littlevgl-8/lvgl  -DUSE_SDL=1

project(renise C CXX)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()


option(USE_SDL "Use SDL2 backend" OFF)
option(USE_SUNXIFB "Use USE_SUNXIFB backend" ON)

if(CMAKE_FIND_ROOT_PATH)
    foreach(_root ${CMAKE_FIND_ROOT_PATH})
        if(EXISTS "${_root}/include")
            include_directories("${_root}/include")
        endif()
        if(EXISTS "${_root}/lib")
            link_directories("${_root}/lib")
        endif()
    endforeach()
endif()


if(NOT LVGL_DIR)
    message(FATAL_ERROR "LVGL_DIR non definito")
endif()

if(LVGL_PREBUILT_DIR)
    message(STATUS "Using prebuilt LVGL from ${LVGL_PREBUILT_DIR}")

    add_library(lvgl STATIC IMPORTED)
    set_target_properties(lvgl PROPERTIES
        IMPORTED_LOCATION "${LVGL_PREBUILT_DIR}/liblvgl.a"
    )

    add_library(lv_drivers STATIC IMPORTED)
    set_target_properties(lv_drivers PROPERTIES
        IMPORTED_LOCATION "${LVGL_PREBUILT_DIR}/liblv_drivers.a"
    )
else()
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/lvgl" "${CMAKE_CURRENT_BINARY_DIR}/lvgl_build")
endif()

message(STATUS "CMAKE_SOURCE_DIR = ${CMAKE_SOURCE_DIR}")
# =========================
# Source files
# =========================
file(GLOB_RECURSE APP_SOURCES
    ${CMAKE_SOURCE_DIR}/*.c
    ${CMAKE_SOURCE_DIR}/*.cpp
    ${CMAKE_SOURCE_DIR}/*.cc
)

add_executable(renise
    ${APP_SOURCES}
)

if(LVGL_PREBUILT_DIR)
    target_include_directories(renise PRIVATE
        "${LVGL_DIR}/src"
        "${LVGL_DIR}/.."
        "${CMAKE_CURRENT_SOURCE_DIR}/lvgl"
    )
endif()

if(USE_SDL)
    message(STATUS "USE_SDL = ON")
    find_package(SDL2 REQUIRED)
    target_compile_definitions(renise PRIVATE
        USE_SDL=1
    )
endif()

if(USE_SUNXIFB)
    target_compile_definitions(renise PRIVATE
        USE_SUNXIFB=1
    )
endif()


target_link_libraries(renise PRIVATE
    lvgl
    lv_drivers
    cdio
    asound
    pthread
    vncserver
)
if(USE_SDL)
    target_link_libraries(renise PRIVATE
        SDL2::SDL2
    )
endif()

install(TARGETS renise
    RUNTIME DESTINATION bin
)

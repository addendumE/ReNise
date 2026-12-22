cmake_minimum_required(VERSION 3.4.3)
project(renise_lvgl C)

option(USE_SDL "Use SDL2 backend" OFF)
option(USE_SUNXIFB "Use USE_SUNXIFB backend" ON)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    if(NOT CMAKE_BUILD_TYPE)
        set(CMAKE_BUILD_TYPE Release)
    endif()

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
endif()

if(NOT LVGL_DIR)
    message(FATAL_ERROR "LVGL_DIR non definito")
endif()

set(LV_DRIVERS_DIR
    "${LVGL_DIR}/../lv_drivers"
)

file(GLOB_RECURSE LVGL_SOURCES
    "${LVGL_DIR}/src/*.c"
)

if(NOT LVGL_SOURCES)
    message(FATAL_ERROR "Nessun sorgente LVGL trovato")
endif()

file(GLOB_RECURSE LV_DRIVERS_SOURCES
    "${LV_DRIVERS_DIR}/*.c"
)

if(NOT LV_DRIVERS_SOURCES)
    message(FATAL_ERROR "Nessun sorgente LVGL DRIVER trovato")
endif()

add_library(lvgl STATIC
    ${LVGL_SOURCES}
)

add_library(lv_drivers STATIC
    ${LV_DRIVERS_SOURCES}
)

target_include_directories(lvgl PUBLIC
    "${LVGL_DIR}/src"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_include_directories(lv_drivers PUBLIC
    "${LVGL_DIR}/.."
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_definitions(lvgl PRIVATE
    LV_CONF_INCLUDE_SIMPLE
)

target_compile_definitions(lv_drivers PRIVATE
    LV_CONF_INCLUDE_SIMPLE
)

if(USE_SDL)
    target_compile_definitions(lv_drivers PRIVATE
        USE_SDL=1
    )
endif()

if(USE_SUNXIFB)
    target_compile_definitions(lv_drivers PRIVATE
        USE_SUNXIFB=1
    )
endif()

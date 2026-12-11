cmake_minimum_required(VERSION 3.24)

project(Sharizard C CXX)


include(CheckIncludeFile)


function(supply_compat_header name)
    check_include_file(${name}.h has_compat_header)
    if(NOT has_compat_header)
        include_directories(inc/compat/${name})
    endif()
endfunction()

supply_compat_header(stdbool)
supply_compat_header(stdint)


if ("${CMAKE_PROJECT_NAME}" STREQUAL "${PROJECT_NAME}")
    if (DOS)
        add_compile_options(-mcmodel=small)
        add_link_options(-mcmodel=small)
        include_directories(SYSTEM BEFORE ${CMAKE_SOURCE_DIR}/ext/nicetia16-i8088/include/c++/6.3.0)
        link_directories(BEFORE ${CMAKE_SOURCE_DIR}/ext/nicetia16-i8088/lib)
    endif()
endif()


add_library(sharizard STATIC)
target_include_directories(sharizard PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/inc>")

if(NOT MSVC)
    target_compile_options(sharizard PRIVATE -Wall -Werror)

    if (APPLE)
        target_compile_options(sharizard PRIVATE -Wno-deprecated-declarations)
    endif()
endif()

if(NOT WIN32)
    set_property(TARGET sharizard PROPERTY CXX_STANDARD 14)
    target_link_libraries(sharizard -lstdc++)
endif()

add_subdirectory(src)

if ("${CMAKE_PROJECT_NAME}" STREQUAL "${PROJECT_NAME}")
    install(TARGETS sharizard DESTINATION .)
endif()

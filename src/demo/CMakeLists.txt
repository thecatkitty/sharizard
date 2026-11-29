if(WIN32)
    add_executable(demo demo.c)
    target_link_libraries(demo sharizard)

    target_sources(demo PRIVATE windows.c demo.rc)
    target_link_libraries(demo comctl32)
endif()

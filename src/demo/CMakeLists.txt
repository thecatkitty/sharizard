add_executable(demo demo.c)
target_link_libraries(demo sharizard)

if(WIN32)
    target_sources(demo PRIVATE windows.c demo.rc)
    target_link_libraries(demo comctl32)
else()
    target_sources(demo PRIVATE canvas.c)
endif()

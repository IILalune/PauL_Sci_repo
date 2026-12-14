add_library(project1_clock STATIC
    Clock.cpp
    Clock.h
)

target_include_directories(project1_clock PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(project1_clock_app
    Clock_main.cpp
)

target_link_libraries(project1_clock_app PRIVATE
    project1_clock
)
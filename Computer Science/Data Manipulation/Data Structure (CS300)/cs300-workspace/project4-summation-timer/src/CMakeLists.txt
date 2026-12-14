add_library(project4_summation_timer STATIC
    OneToNSumCalculator.cpp
)

target_include_directories(project4_summation_timer PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(project4_summation_timer_app
    summation_timer_main.cpp
)

target_link_libraries(project4_summation_timer_app PRIVATE
    project4_summation_timer
)

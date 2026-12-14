add_library(project5_airport_runway STATIC
    Airport.cpp
    Airport.h
    ArrayQueue.h
    ArrayQueue.cpp
    QueueInterface.h
)

target_include_directories(project5_airport_runway PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

add_executable(project5_airport_runway_app
    main.cpp
)

target_link_libraries(project5_airport_runway_app PRIVATE
    project5_airport_runway
)

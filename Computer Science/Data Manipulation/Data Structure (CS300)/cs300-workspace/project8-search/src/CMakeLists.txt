# hashed_map.cpp is not listed: hashed_map.h includes it at the end (templates).
add_library(search_lib
  hash_code.cpp
  posting_list.cpp
  prime_util.cpp
  search_engine.cpp
  text_io.cpp)
target_include_directories(search_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(project8_app main.cpp)
target_link_libraries(project8_app PRIVATE search_lib)

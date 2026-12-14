add_library(huffman_lib
  FrequencyCounter.cpp
  TextIO.cpp
  HuffmanCoder.cpp)
target_include_directories(huffman_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(project7_app main.cpp)
target_link_libraries(project7_app PRIVATE huffman_lib)

cmake_minimum_required(VERSION 4.3.1)

add_library(meca_logger INTERFACE)
target_include_directories(meca_logger INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/MECA
    ${CMAKE_CURRENT_SOURCE_DIR}/Logger
)

add_library(pokit INTERFACE)
target_include_directories(pokit INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/Pokit
)

project(Examples)
#Meca examples
add_executable(Example1_meca MECA/Example1.cpp)
target_link_libraries(Example1_meca PRIVATE meca_logger)

add_executable(Example2_meca MECA/Example2.cpp)
target_link_libraries(Example2_meca PRIVATE meca_logger)

add_executable(Example3_meca MECA/Example3.cpp)
target_link_libraries(Example3_meca PRIVATE meca_logger)

#Pokit examples
add_executable(Example1_pokit Pokit/Example1.cpp)
target_link_libraries(Example1_pokit PRIVATE pokit)
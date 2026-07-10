cmake_minimum_required(VERSION 3.10)
project(MyProject C)

set(CMAKE_C_STANDARD 99)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

set(SOURCES
    src/main.c
    src/graph.c
    src/graph_algo.c
    src/graph_shortest.c
    src/graph_mst.c
    src/graph_io.c
)

add_executable(graph_app ${SOURCES})

set_target_properties(graph_app PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
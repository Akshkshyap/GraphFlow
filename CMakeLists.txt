cmake_minimum_required(VERSION 3.16)

project(GraphFlow)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Crow REQUIRED)

# Graph engine
add_library(graph_engine
    backend/src/Graph.cpp
    backend/src/GraphAlgorithms.cpp
)

target_include_directories(graph_engine PUBLIC
    backend/include
)

# Terminal simulator
add_executable(simulator
    backend/src/main.cpp
)

target_link_libraries(simulator PRIVATE
    graph_engine
)

# Backend server
add_executable(server
    backend/src/server.cpp
)

target_link_libraries(server PRIVATE
    graph_engine
    Crow::Crow
)

# Automated graph tests

enable_testing()

add_executable(graph_tests
    backend/tests/GraphTest.cpp
)

target_link_libraries(graph_tests PRIVATE
    graph_engine
)

# Keep assertions enabled in tests on GCC/Clang
target_compile_options(graph_tests PRIVATE -UNDEBUG)

add_test(NAME GraphTests COMMAND graph_tests)
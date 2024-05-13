cmake_minimum_required(VERSION 3.26)
project(DA2324_PRJ2_G106)

set(CMAKE_CXX_STANDARD 17)
set( CMAKE_BUILD_TYPE_TMP "${CMAKE_BUILD_TYPE}" )
set( CMAKE_BUILD_TYPE "Release" )
add_subdirectory(lib/googletest)
include_directories(lib/googletest/googletest/include)
include_directories(lib/googletest/googlemock/include)
include_directories(src)

set( CMAKE_BUILD_TYPE ${CMAKE_BUILD_TYPE_TMP} )

add_executable(DA2324_PRJ2_G106 main.cpp
        src/Vertex.cpp
        src/Edge.cpp
        src/Graph.cpp
        src/DataManager.cpp
        src/TSPSolver.cpp
        src/Menu.cpp
        src/Menu.h
        src/LogStream.h
)

add_executable(GraphTest tests/Graph_test.cpp
        src/Vertex.cpp
        src/Edge.cpp
        src/Graph.cpp)

add_executable(DataManagerTest tests/DataManager_test.cpp
        src/Vertex.cpp
        src/Edge.cpp
        src/Graph.cpp
        src/DataManager.cpp)

add_executable(TSPSolverTest tests/TSPSolver_test.cpp
        src/Vertex.cpp
        src/Edge.cpp
        src/Graph.cpp
        src/TSPSolver.cpp)

add_executable(MutablePriorityQueueTest tests/MutablePriorityQueue_test.cpp
        src/Vertex.cpp
        src/Edge.cpp
        src/Graph.cpp
)

target_link_libraries(GraphTest gtest gtest_main)
target_link_libraries(DataManagerTest gtest gtest_main)
target_link_libraries(TSPSolverTest gtest gtest_main)
target_link_libraries(MutablePriorityQueueTest gtest gtest_main)
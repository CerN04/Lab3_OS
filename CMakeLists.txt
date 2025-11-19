cmake_minimum_required(VERSION 3.10)
project(lab3_OS)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)
include_directories(src)


set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -pthread")

set(LIB_SOURCES
    src/ProcessManager.cpp
    src/SharedMemory.cpp
)
set(LIB_HEADERS
    include/ProcessManager.h
    include/SharedMemory.hpp
)

add_library(processlib STATIC ${LIB_SOURCES} ${LIB_HEADERS})
target_include_directories(processlib PUBLIC include)


add_executable(parent parent.cpp)
add_executable(child1 child1.cpp)
add_executable(child2 child2.cpp)

target_link_libraries(parent processlib pthread rt)
target_link_libraries(child1 processlib pthread rt)
target_link_libraries(child2 processlib pthread rt)


target_include_directories(parent PRIVATE include)
target_include_directories(child1 PRIVATE include)
target_include_directories(child2 PRIVATE include)
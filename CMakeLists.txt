cmake_minimum_required(VERSION 3.22.1)
set(CMAKE_EXPORT_COMPILE_COMMANDS)
set(PROJECT_NAME cpp_join_server)
project(${PROJECT_NAME} CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Boost REQUIRED COMPONENTS system)
find_package(Threads REQUIRED)

add_executable(${PROJECT_NAME} 
main.cpp
./database/database.cpp
./database/session.cpp
)
target_link_libraries(${PROJECT_NAME} PRIVATE 
    Boost::boost
    Boost::system
    Threads::Threads
)


cmake_minimum_required(VERSION 3.10)

project(MonopolyServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

file(GLOB_RECURSE SOURCES
    "server/main.cpp"
    "server/core/*.cpp"
    "server/logic/*.cpp"
    "server/models/*.cpp"
    "server/network/*.cpp"
    "server/protocol/*.cpp"
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/libs/asio
    ${CMAKE_SOURCE_DIR}/libs/websocket
    ${CMAKE_SOURCE_DIR}/libs/json
    
    ${CMAKE_SOURCE_DIR}/core
    ${CMAKE_SOURCE_DIR}/models
    ${CMAKE_SOURCE_DIR}/network
    ${CMAKE_SOURCE_DIR}/protocol
    
    ${CMAKE_SOURCE_DIR}/logic
    ${CMAKE_SOURCE_DIR}/logic/commands
    ${CMAKE_SOURCE_DIR}/logic/controllers
    ${CMAKE_SOURCE_DIR}/logic/match
)

target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "" FORCE)

include(FetchContent)
FetchContent_Declare(
    unittest-cpp
    GIT_REPOSITORY https://github.com/unittest-cpp/unittest-cpp.git
    GIT_TAG        v2.0.0
)
FetchContent_MakeAvailable(unittest-cpp)

file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")

file(GLOB_RECURSE GAME_SOURCES 
    "models/*.cpp" 
    "logic/*.cpp" 
    "protocol/*.cpp" 
    "core/*.cpp"
)

add_executable(MonopolyTests ${TEST_SOURCES} ${GAME_SOURCES})

target_include_directories(MonopolyTests PRIVATE 
    ${CMAKE_SOURCE_DIR}/libs/asio
    ${CMAKE_SOURCE_DIR}/libs/websocket
    ${CMAKE_SOURCE_DIR}/libs/json
    ${unittest-cpp_SOURCE_DIR}/UnitTest++
)

target_link_libraries(MonopolyTests PRIVATE Threads::Threads UnitTest++)

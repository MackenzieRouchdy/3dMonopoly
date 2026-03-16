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
    ${CMAKE_SOURCE_DIR}/server
    ${CMAKE_SOURCE_DIR}/server/libs/websocketpp
    ${CMAKE_SOURCE_DIR}/server/libs/asio/asio/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads)

# COMPILATION DES TESTS (Décommenter plus tard)
# file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")
# add_executable(MonopolyTests ${TEST_SOURCES})
# target_include_directories(MonopolyTests PRIVATE ${CMAKE_SOURCE_DIR}/libs/asio/include ${CMAKE_SOURCE_DIR}/libs/websocketpp ${CMAKE_SOURCE_DIR}/libs/nlohmann)
# target_link_libraries(MonopolyTests PRIVATE Threads::Threads)

cmake_minimum_required(VERSION 3.10)

project(MonopolyServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

file(GLOB_RECURSE SOURCES "main.cpp" "core/*.cpp" "logic/*.cpp" "models/*.cpp" "network/*.cpp" "protocol/*.cpp")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
# Librairies externes
    ${CMAKE_SOURCE_DIR}/libs/asio
    ${CMAKE_SOURCE_DIR}/libs/websocket
    ${CMAKE_SOURCE_DIR}/libs/json
    
    # Tes dossiers principaux
    ${CMAKE_SOURCE_DIR}/core
    ${CMAKE_SOURCE_DIR}/models
    ${CMAKE_SOURCE_DIR}/network
    ${CMAKE_SOURCE_DIR}/protocol
    
    # Tes dossiers logiques (Il faut tous les lister !)
    ${CMAKE_SOURCE_DIR}/logic
    ${CMAKE_SOURCE_DIR}/logic/commands
    ${CMAKE_SOURCE_DIR}/logic/controllers
    ${CMAKE_SOURCE_DIR}/logic/match
)

target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads)

# COMPILATION DES TESTS (Décommenter plus tard)
# file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")
# add_executable(MonopolyTests ${TEST_SOURCES})
# target_include_directories(MonopolyTests PRIVATE ${CMAKE_SOURCE_DIR}/libs/asio/include ${CMAKE_SOURCE_DIR}/libs/websocketpp ${CMAKE_SOURCE_DIR}/libs/nlohmann)
# target_link_libraries(MonopolyTests PRIVATE Threads::Threads)

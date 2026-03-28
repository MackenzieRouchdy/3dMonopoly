cmake_minimum_required(VERSION 3.10)
project(MonopolyServer)

option(BUILD_TESTS "Build Unit Tests" OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

file(GLOB_RECURSE SOURCES
    "main.cpp"
    "core/*.cpp"
    "logic/*.cpp"
    "models/*.cpp"
    "network/*.cpp"
    "protocol/*.cpp"
    "../database/*.cpp"
    "../database/access/*.cpp"
    "../database/repositories/*.cpp"
)

list(FILTER SOURCES EXCLUDE REGEX ".*/tests/.*\\.cpp$")

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/..
    ${CMAKE_SOURCE_DIR}/../server
    ${CMAKE_SOURCE_DIR}/../libs/asio
    ${CMAKE_SOURCE_DIR}/../libs/websocket
    ${CMAKE_SOURCE_DIR}/../libs/json
    ${PQXX_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Threads::Threads
    ${PQXX_LIBRARIES}
)

if(BUILD_TESTS)
    file(GLOB_RECURSE TEST_SOURCES
        "tests/*.cpp"
        "core/*.cpp"
        "logic/*.cpp"
        "models/*.cpp"
        "network/*.cpp"
        "protocol/*.cpp"
        "../database/*.cpp"
        "../database/access/*.cpp"
        "../database/repositories/*.cpp"
    )

    list(FILTER TEST_SOURCES EXCLUDE REGEX ".*/main\\.cpp$")

    add_executable(MonopolyTests ${TEST_SOURCES})

    target_include_directories(MonopolyTests PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/..
        ${CMAKE_SOURCE_DIR}/../server
        ${CMAKE_SOURCE_DIR}/../libs/asio
        ${CMAKE_SOURCE_DIR}/../libs/websocket
        ${CMAKE_SOURCE_DIR}/../libs/json
        ${PQXX_INCLUDE_DIRS}
    )

    target_link_libraries(MonopolyTests PRIVATE
        Threads::Threads
        ${PQXX_LIBRARIES}
    )
endif()
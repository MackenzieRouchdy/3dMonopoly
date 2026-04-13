cmake_minimum_required(VERSION 3.10)
project(MonopolyServer)

option(BUILD_TESTS "Build Unit Tests" ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED libpqxx)

# ─── Sources du serveur ───────────────────────────────────────────────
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
    ${CMAKE_SOURCE_DIR}/core
    ${CMAKE_SOURCE_DIR}/logic
    ${CMAKE_SOURCE_DIR}/logic/commands/
    ${CMAKE_SOURCE_DIR}/logic/commands/Game
    ${CMAKE_SOURCE_DIR}/logic/commands/Lobby
    ${CMAKE_SOURCE_DIR}/logic/controllers
    ${CMAKE_SOURCE_DIR}/logic/match
    ${CMAKE_SOURCE_DIR}/models
    ${CMAKE_SOURCE_DIR}/network
    ${CMAKE_SOURCE_DIR}/protocol
    ${CMAKE_SOURCE_DIR}/libs/asio/asio/include
    ${CMAKE_SOURCE_DIR}/libs/websocketpp
    ${CMAKE_SOURCE_DIR}/libs/json
    ${CMAKE_SOURCE_DIR}/../database
    ${CMAKE_SOURCE_DIR}/../database/access
    ${PQXX_INCLUDE_DIRS}
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    Threads::Threads
    ${PQXX_LIBRARIES}
)

# ─── Tests ───────────────────────────────────────────────────────────
if(BUILD_TESTS)
    include(FetchContent)
    FetchContent_Declare(
        unittest-cpp
        GIT_REPOSITORY https://github.com/unittest-cpp/unittest-cpp.git
        GIT_TAG        v2.0.0
    )
    FetchContent_MakeAvailable(unittest-cpp)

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
        ${CMAKE_SOURCE_DIR}/core
        ${CMAKE_SOURCE_DIR}/logic
        ${CMAKE_SOURCE_DIR}/logic/commands
        ${CMAKE_SOURCE_DIR}/logic/controllers
        ${CMAKE_SOURCE_DIR}/logic/match
        ${CMAKE_SOURCE_DIR}/models
        ${CMAKE_SOURCE_DIR}/network
        ${CMAKE_SOURCE_DIR}/protocol
        ${CMAKE_SOURCE_DIR}/libs/asio/asio/include
        ${CMAKE_SOURCE_DIR}/libs/websocketpp
        ${CMAKE_SOURCE_DIR}/libs/json
        ${CMAKE_SOURCE_DIR}/../database
        ${CMAKE_SOURCE_DIR}/../database/access
        ${PQXX_INCLUDE_DIRS}
        ${unittest-cpp_SOURCE_DIR}/UnitTest++
    )

    target_link_libraries(MonopolyTests PRIVATE
        Threads::Threads
        ${PQXX_LIBRARIES}
        UnitTest++
    )
endif()

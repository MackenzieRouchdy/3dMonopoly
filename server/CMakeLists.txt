cmake_minimum_required(VERSION 3.10)
project(MonopolyServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

# 1) Code commun (sans main.cpp) -> une lib interne
file(GLOB_RECURSE LIB_SOURCES
    "core/*.cpp"
    "logic/*.cpp"
    "models/*.cpp"
    "network/*.cpp"
    "protocol/*.cpp"
)

add_library(monopoly_lib STATIC ${LIB_SOURCES})

target_include_directories(monopoly_lib PUBLIC
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/libs/asio
    ${CMAKE_SOURCE_DIR}/libs/websocket
    ${CMAKE_SOURCE_DIR}/libs/json
)

target_link_libraries(monopoly_lib PUBLIC Threads::Threads)

# 2) Exécutable serveur (main.cpp + lib)
add_executable(MonopolyServer main.cpp)
target_link_libraries(MonopolyServer PRIVATE monopoly_lib)

# 3) Tests (UnitTest++)
include(FetchContent)
FetchContent_Declare(
    unittest-cpp
    GIT_REPOSITORY https://github.com/unittest-cpp/unittest-cpp.git
    GIT_TAG        v2.0.0
)
FetchContent_MakeAvailable(unittest-cpp)

file(GLOB_RECURSE TEST_SOURCES
    "tests/*.cpp"
)

add_executable(MonopolyTests ${TEST_SOURCES})

target_include_directories(MonopolyTests PRIVATE
    ${CMAKE_SOURCE_DIR}
    ${CMAKE_SOURCE_DIR}/libs/asio
    ${CMAKE_SOURCE_DIR}/libs/websocket
    ${CMAKE_SOURCE_DIR}/libs/json
    ${unittest-cpp_SOURCE_DIR}/UnitTest++
)

target_link_libraries(MonopolyTests PRIVATE monopoly_lib UnitTest++)

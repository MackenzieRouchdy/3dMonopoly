cmake_minimum_required(VERSION 3.10)
project(MonopolyServer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -g")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")

find_package(Threads REQUIRED)

# Demander à CMake de trouver OpenSSL sur le système
find_package(OpenSSL REQUIRED)

# 1) Code commun (sans main.cpp) -> une lib interne
file(GLOB_RECURSE LIB_SOURCES
    "server/core/*.cpp"
    "server/logic/*.cpp"
    "server/models/*.cpp"
    "server/network/*.cpp"
    "server/protocol/*.cpp"
    "database/access/*.cpp"
)

add_library(monopoly_lib STATIC ${LIB_SOURCES})

target_include_directories(monopoly_lib PUBLIC
    ${CMAKE_SOURCE_DIR}/server/core
    ${CMAKE_SOURCE_DIR}/server/models
    ${CMAKE_SOURCE_DIR}/server/network
    ${CMAKE_SOURCE_DIR}/server/protocol
    ${CMAKE_SOURCE_DIR}/database/access
    
    ${CMAKE_SOURCE_DIR}/server/logic
    ${CMAKE_SOURCE_DIR}/server/logic/commands
    ${CMAKE_SOURCE_DIR}/server/logic/commands/Game
    ${CMAKE_SOURCE_DIR}/server/logic/commands/Lobby
    ${CMAKE_SOURCE_DIR}/server/logic/controllers
    ${CMAKE_SOURCE_DIR}/server/logic/match
)

target_include_directories(monopoly_lib SYSTEM PUBLIC
    ${CMAKE_SOURCE_DIR}/server/libs/asio/asio/include   # <-- Le fameux double asio
    ${CMAKE_SOURCE_DIR}/server/libs/websocketpp         # <-- Le double websocketpp
    ${CMAKE_SOURCE_DIR}/server/libs/json
)

target_link_libraries(monopoly_lib PUBLIC Threads::Threads pqxx pq OpenSSL::SSL OpenSSL::Crypto)

# Exécutable serveur
add_executable(MonopolyServer server/main.cpp)
target_link_libraries(MonopolyServer PRIVATE monopoly_lib)

# 3) Tests (UnitTest++)
# include(FetchContent)
# FetchContent_Declare(
#     unittest-cpp
#     GIT_REPOSITORY https://github.com/unittest-cpp/unittest-cpp.git
#     GIT_TAG        v2.0.0
# )
# FetchContent_MakeAvailable(unittest-cpp)

# file(GLOB_RECURSE TEST_SOURCES
#     "server/tests/*.cpp"
# )

# add_executable(MonopolyTests ${TEST_SOURCES})

# target_include_directories(MonopolyTests PRIVATE 
#     ${unittest-cpp_SOURCE_DIR}/UnitTest++
# )

# target_link_libraries(MonopolyTests PRIVATE monopoly_lib UnitTest++)

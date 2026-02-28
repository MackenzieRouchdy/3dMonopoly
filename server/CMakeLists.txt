cmake_minimum_required(VERSION 3.16)
project(monopoly_server LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- executable ---
add_executable(monopoly_server
    main.cpp
    core/ThreadSafeQueue.cpp
)

target_include_directories(monopoly_server PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

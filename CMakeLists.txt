cmake_minimum_required(VERSION 3.10)
project(MonopolyServer)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- 1) OPTIMISATIONS DE COMPILATION ---

# CCACHE : Accélère les recompilations suivantes
find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
endif()

# ASAN & DEBUG : Détection des fuites mémoire et erreurs de segmentation
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fsanitize=address -g")
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fsanitize=address")

# MOLD : Linker ultra-rapide (indispensable sur Arch Linux pour gagner du temps)
set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -fuse-ld=mold")
set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} -fuse-ld=mold")

# On ignore les alertes de dépréciation OpenSSL 3.0 pour y voir clair dans les logs
add_definitions(-Wno-deprecated-declarations)

# --- 2) RECHERCHE DES DÉPENDANCES SYSTÈME ---
find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED)

# --- 3) LIBRAIRIE INTERNE (monopoly_lib) ---
# On regroupe toute la logique pour ne pas la compiler deux fois
file(GLOB_RECURSE LIB_SOURCES 
    "server/core/*.cpp" 
    "server/logic/*.cpp" 
    "server/models/*.cpp" 
    "server/network/*.cpp" 
    "server/protocol/*.cpp" 
    "database/access/*.cpp"
)

add_library(monopoly_lib STATIC ${LIB_SOURCES})

# ÉTAPE CRUCIALE : On définit les dossiers d'inclusion en PUBLIC.
# Cela signifie que tout ce qui se lie à monopoly_lib (Serveur et Tests)
# héritera AUTOMATIQUEMENT de ces chemins vers tes .hpp et libs locales.
target_include_directories(monopoly_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/server/core
    ${CMAKE_CURRENT_SOURCE_DIR}/server/models
    ${CMAKE_CURRENT_SOURCE_DIR}/server/models/tile
    ${CMAKE_CURRENT_SOURCE_DIR}/server/network
    ${CMAKE_CURRENT_SOURCE_DIR}/server/protocol
    ${CMAKE_CURRENT_SOURCE_DIR}/database/access
    ${CMAKE_CURRENT_SOURCE_DIR}/server/logic
    ${CMAKE_CURRENT_SOURCE_DIR}/server/logic/commands
    ${CMAKE_CURRENT_SOURCE_DIR}/server/logic/commands/Game
    ${CMAKE_CURRENT_SOURCE_DIR}/server/logic/commands/Lobby
    ${CMAKE_CURRENT_SOURCE_DIR}/server/logic/controllers
    ${CMAKE_CURRENT_SOURCE_DIR}/server/logic/match
    # Chemins vers tes bibliothèques locales fournies dans le dépôt
    ${CMAKE_CURRENT_SOURCE_DIR}/server/libs/asio/asio/include
    ${CMAKE_CURRENT_SOURCE_DIR}/server/libs/websocketpp
    ${CMAKE_CURRENT_SOURCE_DIR}/server/libs/json
)

target_link_libraries(monopoly_lib PUBLIC 
    Threads::Threads 
    pqxx 
    pq 
    OpenSSL::SSL 
    OpenSSL::Crypto
)

# --- 4) EXÉCUTABLE SERVEUR ---
add_executable(MonopolyServer server/main.cpp)
target_link_libraries(MonopolyServer PRIVATE monopoly_lib)

# --- 3) Section Tests ---

# --- Section Tests ---
file(GLOB_RECURSE TEST_SOURCES "${CMAKE_SOURCE_DIR}/server/tests/*.cpp")

if(TEST_SOURCES)
    message(STATUS "Tests trouvés : ${TEST_SOURCES}")
    add_executable(MonopolyTests ${TEST_SOURCES})

    # Inclusions miroirs de ta bibliothèque
    target_include_directories(MonopolyTests PRIVATE
        ${CMAKE_SOURCE_DIR}/server/core
        ${CMAKE_SOURCE_DIR}/server/models
        ${CMAKE_SOURCE_DIR}/server/models/tile
        ${CMAKE_SOURCE_DIR}/server/network
        ${CMAKE_SOURCE_DIR}/server/protocol
        ${CMAKE_SOURCE_DIR}/database/access
        ${CMAKE_SOURCE_DIR}/server/logic
        ${CMAKE_SOURCE_DIR}/server/logic/commands
        ${CMAKE_SOURCE_DIR}/server/logic/commands/Game
        ${CMAKE_SOURCE_DIR}/server/logic/commands/Lobby
        ${CMAKE_SOURCE_DIR}/server/logic/controllers
        ${CMAKE_SOURCE_DIR}/server/logic/match
        ${CMAKE_SOURCE_DIR}/server/tests/
        "/usr/include/UnitTest++"
    )

    # Inclusions des libs locales
    target_include_directories(MonopolyTests SYSTEM PRIVATE
        ${CMAKE_SOURCE_DIR}/server/libs/asio/asio/include
        ${CMAKE_SOURCE_DIR}/server/libs/websocketpp
        ${CMAKE_SOURCE_DIR}/server/libs/json
    )

    # Liens
    target_link_libraries(MonopolyTests PRIVATE 
        monopoly_lib 
        UnitTest++
        OpenSSL::SSL 
        OpenSSL::Crypto
        Threads::Threads
    )

    enable_testing()
endif()

#include <iostream>
#include "network/NetworkServer.hpp"

int main() {
    std::cout << "monopoly_server starting...\n";
    NetworkServer server;
    server.run();
    return 0;
}

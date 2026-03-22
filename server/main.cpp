#include <iostream>
#include <thread>

#include "ThreadSafeQueue.hpp"
#include "NetworkServer.hpp"
#include "LogicDispatcher.hpp"
// #include "DatabaseManager.hpp"

int main() {

    // try {
    //     //DatabaseManager::getInstance(); 
        
    //     ThreadSafeQueue messageQueue;
        
    //     int port = 8080;
    //     NetworkServer networkServer(messageQueue, port);
    //     LogicDispatcher logicDispatcher(messageQueue, networkServer);
        
    //     std::thread logicThread(&LogicDispatcher::run, &logicDispatcher);
    //     std::thread networkThread(&NetworkServer::listen, &networkServer);
        
    //     networkThread.join();
    //     logicThread.join();

    // } catch (const std::exception& e) {
    //     return 1;
    // }

    return 0;
}

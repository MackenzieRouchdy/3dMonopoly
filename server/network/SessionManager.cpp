#include "SessionManager.hpp"

SessionManager SessionManager::instance;

int SessionManager::addNewSession(ConnectionHandle hdl) {
    int newID = nextSession++;

    sessions.emplace(newID, Session(hdl));
    handleToIDMap[hdl] = newID;

    return newID;
}

void SessionManager::removeSessionByHandle(ConnectionHandle hdl) {
    auto it = handleToIDMap.find(hdl);

    // Check if the connection exists
    if (it != handleToIDMap.end()) {
        
        // Extract the clientID from the map iterator
        int clientID = it->second; 

        // 3. Erase the data from both maps
        sessions.erase(clientID);
        handleToIDMap.erase(it);
    }
}

void SessionManager::markDisconnected(ConnectionHandle hdl) {
    auto it = handleToIDMap.find(hdl);

    if (it != handleToIDMap.end()) {
        int clientID = it->second;

        Session* session = getSession(clientID);
        if (session != nullptr) {
            session->setConnected(false);
        }

        handleToIDMap.erase(it);
    }
}

bool SessionManager::rebind(int clientID, ConnectionHandle newHdl) {
    Session* session = getSession(clientID);

    if (session == nullptr) {
        return false;
    }

    for (auto it = handleToIDMap.begin(); it != handleToIDMap.end(); ) {
        if (it->second == clientID) {
            it = handleToIDMap.erase(it);
        } else {
            ++it;
        }
    }

    session->setHandle(newHdl);
    session->setConnected(true);
    session->setIntentionalDisconnect(false);

    handleToIDMap[newHdl] = clientID;

    return true;
}

Session* SessionManager::getSession(int clientID) {
    auto it = sessions.find(clientID);

    if (it != sessions.end())
        return &(it->second);
    
    return nullptr;
}

SessionManager* SessionManager::getInstance() {
    return &instance;
}

int SessionManager::getClientIDFromHandle(ConnectionHandle hdl) {
    auto it = handleToIDMap.find(hdl);

    if (it == handleToIDMap.end()) {
        return -1;
    }

    return it->second;
}

void SessionManager::setUserID(int clientID, int userID) {
    Session* session = getSession(clientID);
    if (session != nullptr) {
        session->setUserID(userID);
    }
}

int SessionManager::getUserID(int clientID) {
    Session* session = getSession(clientID);
    if (session == nullptr) {
        return -1;
    }

    return session->getUserID();
}

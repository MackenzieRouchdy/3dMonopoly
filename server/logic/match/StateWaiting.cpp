#include "StateWaiting.hpp"

bool StateWaiting::canExecute(ICommand* cmd) {
    /*
    if (dynamic_cast<CmdJoinLobby*>(cmd)) return true;
    if (dynamic_cast<CmdLeaveLobby*>(cmd)) return true;
    if (dynamic_cast<CmdReady*>(cmd)) return true;
    if (dynamic_cast<CmdStartGame*>(cmd)) return true;
    */

    return false;
}

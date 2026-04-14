#pragma once

class IMatchState {
public:
    virtual bool canExecute(int mainID, int subID) = 0;
};

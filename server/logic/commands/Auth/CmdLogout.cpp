#include "CmdLogout.hpp"

namespace Monopoly::Auth {
    void CmdLogout::execute(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        // pass
    }
    
    void CmdLogout::run(Match* match, const Message& msg, std::vector<IObserver*> obs) {
        CmdLogout cmd;
        cmd.execute(match, msg, obs);
    }
}

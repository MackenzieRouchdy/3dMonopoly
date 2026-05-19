#pragma once

#include "ICommand.hpp"
#include "IObserver.hpp"
#include "Message.hpp"

namespace Monopoly::Auth {
    class CmdLogout : public ICommand {
    public:
        void execute(Match* match, const Message& msg, std::vector<IObserver*> obs) override;
        
        static void run(Match* match, const Message& msg, std::vector<IObserver*> obs);
    };
}

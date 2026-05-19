#include "CmdRegister.hpp"
#include "Code.hpp"
#include "DatabaseManager.hpp"
#include "IObserver.hpp"
#include "Message.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"

using json = nlohmann::json;

namespace Monopoly::Auth {
    void CmdRegister::execute(Match* match, const Message &msg, std::vector<IObserver *> obs) {
        std::vector<int> recipients = {msg.clientID};

        std::hash<std::string> h;
        bool success = DatabaseManager::createUser(
            msg.data["username"], std::to_string(h(msg.data["password"])));

        if (success) {
            std::cout << "[AuthController] Registration SUCCESS for user: "
                    << msg.data["username"] << std::endl;
            json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, {});
            for (IObserver *o : obs) {
                o->update(response, recipients);
            }

        } else {
            std::cerr << "[AuthController] Registration FAILED for user: "
                    << msg.data["username"] << " (Username taken?)" << std::endl;
            json response = MessageBuilder::buildError(
                msg.mainID, msg.subID, Codes::ErrorCode::USERNAME_TAKEN);
            for (IObserver *o : obs) {
                o->update(response, recipients);
            }
        }
    }

    void CmdRegister::run(Match* match, const Message &msg, std::vector<IObserver *> obs) {
        CmdRegister cmd;
        cmd.execute(match, msg, obs);
    }
}

#include "CmdLogin.hpp"
#include "Code.hpp"
#include "DatabaseManager.hpp"
#include "IObserver.hpp"
#include "Message.hpp"
#include "MessageBuilder.hpp"
#include "json.hpp"
#include <optional>
#include <vector>

using json = nlohmann::json;

namespace Monopoly::Auth {
    void CmdLogin::execute(Match* match, const Message &msg, std::vector<IObserver *> obs) {
        std::vector<int> recipients = {msg.clientID};

        std::hash<std::string> h;
        std::optional<User> loggedInUser = DatabaseManager::login(
            msg.data["username"], std::to_string(h(msg.data["password"])));

        if (loggedInUser.has_value()) {
            std::cout << "[AuthController] Login SUCCESS for user: "
                    << msg.data["username"] << std::endl;
            json response = MessageBuilder::buildResponse(msg.mainID, msg.subID, {});
            for (IObserver *o : obs) {
                o->update(response, recipients);
            }

        } else {
            std::cerr << "[AuthController] Login FAILED for user: "
                    << msg.data["username"] << std::endl;
            json response = MessageBuilder::buildError(msg.mainID, msg.subID,
                                                    Codes::ErrorCode::AUTH_INVALID);
            for (IObserver *o : obs) {
                o->update(response, recipients);
            }
        }
    }

    void CmdLogin::run(Match* match, const Message &msg, std::vector<IObserver *> obs) {
        CmdLogin cmd;
        cmd.execute(match, msg, obs);
    }
}

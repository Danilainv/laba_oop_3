#include "GameFacade.h"

#include "CommandHendler.h"   // полный CommandHehehehendler
#include "Commands.h"         // полный Command

GameFacade::~GameFacade() = default;

void GameFacade::setHandler(std::unique_ptr<CommandHehehehendler> handler) {
    first_handler_ = std::move(handler);
}

CommandResult GameFacade::processInput(const std::string& line) {
    if (!first_handler_) {
        return { false, "no handler configured" };
    }
    auto cmd = first_handler_->hendle(line);
    if (!cmd) {
        return { false, "" };
    }
    return cmd->execute(*this);
}
// Mode ve State değişimi (Command pattern, Dev 3). İşi SmartHome yapar (Dev 2).
#include <ostream>
#include "Prompt.h"
#include "SmartHome.h"
#include "SystemCommands.h"

// [6] Change Mode -----------------------------------------------------------

ChangeModeCommand::ChangeModeCommand(SmartHome& home, Prompt& prompt)
    : MenuCommand(home, prompt) {}

std::string ChangeModeCommand::getTitle() const { return "Change Mode"; }

std::string ChangeModeCommand::execute() {
    char c = 0;
    if (!prompt().askLetter("Mode: (N)ormal, (E)vening, (P)arty, (C)inema: ", "NEPC", 0, c)) {
        return "Change Mode cancelled";
    }
    switch (c) {
    case 'N': home().setMode(MODE_NORMAL);  break;
    case 'E': home().setMode(MODE_EVENING); break;
    case 'P': home().setMode(MODE_PARTY);   break;
    default:  home().setMode(MODE_CINEMA);  break;
    }
    std::string message = "Mode changed to " + home().getModeName();
    out() << message << std::endl;
    return message;
}

// [7] Change State ----------------------------------------------------------

ChangeStateCommand::ChangeStateCommand(SmartHome& home, Prompt& prompt)
    : MenuCommand(home, prompt) {}

std::string ChangeStateCommand::getTitle() const { return "Change State"; }

std::string ChangeStateCommand::execute() {
    char c = 0;
    if (!prompt().askLetter("State: (N)ormal, (H)igh Performance, (L)ow Power, (S)leep,"
                            " (P)revious, Ne(X)t: ", "NHLSPX", 0, c)) {
        return "Change State cancelled";
    }

    // REQ12: geçmiş listesinde geri ve ileri gitme
    if (c == 'P' || c == 'X') {
        bool moved = (c == 'P') ? home().previousState() : home().nextState();
        if (!moved) {
            std::string message = (c == 'P') ? "There is no previous state."
                                             : "There is no next state.";
            out() << message << std::endl;
            return message;
        }
    } else {
        switch (c) {
        case 'N': home().setState(STATE_NORMAL);           break;
        case 'H': home().setState(STATE_HIGH_PERFORMANCE); break;
        case 'L': home().setState(STATE_LOW_POWER);        break;
        default:  home().setState(STATE_SLEEP);            break;
        }
    }

    std::string message = "State changed to " + home().getStateName();
    out() << message << std::endl;
    return message;
}

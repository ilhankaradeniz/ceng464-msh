#ifndef MSH_SYSTEM_COMMANDS_H
#define MSH_SYSTEM_COMMANDS_H

#include "MenuCommand.h"

// [6] Change Mode: Normal, Evening, Party, Cinema (REQ7, LLR-UI-09)
class ChangeModeCommand : public MenuCommand {
public:
    ChangeModeCommand(SmartHome& home, Prompt& prompt);
    virtual std::string getTitle() const;
    virtual std::string execute();
};

// [7] Change State: Normal, High Performance, Low Power, Sleep, previous, next
// (REQ11, REQ12, LLR-UI-15)
class ChangeStateCommand : public MenuCommand {
public:
    ChangeStateCommand(SmartHome& home, Prompt& prompt);
    virtual std::string getTitle() const;
    virtual std::string execute();
};

#endif

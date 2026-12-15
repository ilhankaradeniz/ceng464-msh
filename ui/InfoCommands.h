#ifndef MSH_INFO_COMMANDS_H
#define MSH_INFO_COMMANDS_H

#include "MenuCommand.h"

// [1] Get Home Status: mode, state ve bütün cihazlar (REQ1, LLR-UI-10)
class ShowStatusCommand : public MenuCommand {
public:
    ShowStatusCommand(SmartHome& home, Prompt& prompt);
    virtual std::string getTitle() const;
    virtual std::string execute();
};

// [8] Manual (REQ2, LLR-UI-05)
class ManualCommand : public MenuCommand {
public:
    ManualCommand(SmartHome& home, Prompt& prompt);
    virtual std::string getTitle() const;
    virtual std::string execute();
};

// [9] About: ürün ve geliştirici bilgisi (REQ1, LLR-UI-06)
class AboutCommand : public MenuCommand {
public:
    AboutCommand(SmartHome& home, Prompt& prompt);
    virtual std::string getTitle() const;
    virtual std::string execute();
};

// [10] Shutdown: menüden çıkar, log dosyasını main kapatır (REQ1, REQ4, LLR-UI-08)
class ShutdownCommand : public MenuCommand {
public:
    ShutdownCommand(SmartHome& home, Prompt& prompt);
    virtual std::string getTitle() const;
    virtual std::string execute();
    virtual bool isExit() const;
};

#endif

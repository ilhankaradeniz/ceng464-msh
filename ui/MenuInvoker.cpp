// MenuInvoker: menü döngüsü, Command pattern'in invoker'ı (Dev 3).
#include <ostream>
#include "DeviceCommands.h"
#include "InfoCommands.h"
#include "Logger.h"
#include "MenuCommand.h"
#include "MenuInvoker.h"
#include "SimulateEventCommand.h"
#include "SmartHome.h"
#include "SystemCommands.h"

MenuInvoker::MenuInvoker(SmartHome& home, std::istream& in, std::ostream& out, Timer& timer)
    : prompt_(in, out), dispatcher_(home, timer, out) {
    // Menü seçenekleri (REQ1). Yeni seçenek eklemek için yeni bir komut sınıfı yeter.
    add("1", new ShowStatusCommand(home, prompt_));
    add("2", new AddDeviceCommand(home, prompt_, dispatcher_));
    add("3", new RemoveDeviceCommand(home, prompt_));
    add("4", new PowerCommand(home, prompt_, true));
    add("5", new PowerCommand(home, prompt_, false));
    add("6", new ChangeModeCommand(home, prompt_));
    add("7", new ChangeStateCommand(home, prompt_));
    add("8", new ManualCommand(home, prompt_));
    add("9", new AboutCommand(home, prompt_));
    add("10", new ShutdownCommand(home, prompt_));
    add("0", new SimulateEventCommand(home, prompt_));
}

MenuInvoker::~MenuInvoker() {
    for (std::vector<MenuCommand*>::size_type i = 0; i < commands_.size(); ++i) {
        delete commands_[i];
    }
}

void MenuInvoker::add(const std::string& key, MenuCommand* command) {
    keys_.push_back(key);
    commands_.push_back(command);
}

MenuCommand* MenuInvoker::find(const std::string& key) const {
    for (std::vector<std::string>::size_type i = 0; i < keys_.size(); ++i) {
        if (keys_[i] == key) {
            return commands_[i];
        }
    }
    return NULL;
}

void MenuInvoker::showMenu() {
    std::ostream& out = prompt_.out();
    out << std::endl << "===== MY SWEET HOME (MSH) =====" << std::endl;
    for (std::vector<std::string>::size_type i = 0; i < keys_.size(); ++i) {
        out << (keys_[i].size() == 1 ? " [" : "[") << keys_[i] << "] "
            << commands_[i]->getTitle() << std::endl;
    }
    out << "Select: ";
}

void MenuInvoker::run() {
    Logger& logger = Logger::getInstance();
    std::ostream& out = prompt_.out();
    out << "MY SWEET HOME (MSH)" << std::endl;
    if (logger.isOpen()) {
        out << "Log file is created." << std::endl;   // senaryo adım 1
    }

    for (;;) {
        showMenu();                                    // LLR-UI-01, LLR-UI-02
        std::string key;
        if (!prompt_.readLine(key)) {
            // Giriş bitti (EOF): sonsuz döngüye girmeden kapan
            out << std::endl << "Input ended. MSH is shutting down." << std::endl;
            logger.log("Input ended, shutdown");
            return;
        }

        MenuCommand* command = find(key);
        if (command == NULL) {                         // LLR-UI-07
            out << "Invalid choice. Enter one of the numbers in the menu." << std::endl;
            logger.log("Invalid menu choice: " + key);
            continue;
        }

        out << std::endl;
        logger.log("Menu " + key + ": " + command->execute());   // LLR-COM-02
        if (command->isExit() || prompt_.isClosed()) {
            if (!command->isExit()) {
                out << "Input ended. MSH is shutting down." << std::endl;
                logger.log("Input ended, shutdown");
            }
            return;
        }
    }
}

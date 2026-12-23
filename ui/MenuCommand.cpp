// MenuCommand: menü komutlarının ortak base class'ı (Command pattern, Dev 3).
#include <ostream>
#include <sstream>
#include <vector>
#include "DeviceLabel.h"
#include "MenuCommand.h"
#include "Prompt.h"
#include "SmartHome.h"

MenuCommand::MenuCommand(SmartHome& home, Prompt& prompt) : home_(home), prompt_(prompt) {}
MenuCommand::~MenuCommand() {}

bool MenuCommand::isExit() const { return false; }

SmartHome& MenuCommand::home() { return home_; }
Prompt& MenuCommand::prompt() { return prompt_; }
std::ostream& MenuCommand::out() { return prompt_.out(); }

std::string MenuCommand::label(DeviceType type, int id) {
    std::ostringstream text;
    text << deviceTypeName(type) << " " << id;
    return text.str();
}

std::string MenuCommand::deviceLine(const Device& device) {
    return deviceLabel(device) + ": " + (device.isOn() ? "on" : "off") +
           (device.isActive() ? "" : " INACTIVE") + " - " + device.getInfo();
}

bool MenuCommand::askId(DeviceType type, int& id) {
    std::vector<Device*> devices = home_.getDevices(type);
    if (devices.empty()) {
        out() << "There is no " << deviceTypeName(type) << " in the home." << std::endl;
        return false;
    }
    for (std::vector<Device*>::size_type i = 0; i < devices.size(); ++i) {
        out() << "  " << deviceLine(*devices[i]) << std::endl;
    }
    return prompt_.askNumber(deviceTypeName(type) + " id: ", 1, 1000000, 0, id);
}

Device* MenuCommand::findDevice(DeviceType type, int id) {
    std::vector<Device*> devices = home_.getDevices(type);
    for (std::vector<Device*>::size_type i = 0; i < devices.size(); ++i) {
        if (devices[i]->getId() == id) {
            return devices[i];
        }
    }
    return NULL;
}

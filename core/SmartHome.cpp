// GEÇİCİ İSKELET: Developer 2 bu dosyanın içini dolduracak.
#include "SmartHome.h"

SmartHome::SmartHome() : mode_(NULL), states_(NULL), notifier_(NULL) {}
SmartHome::~SmartHome() {}

std::string SmartHome::getHomeStatus() const {
    return "[iskelet] Home status henuz yazilmadi.";
}

// Facade: cihaz işlerini DeviceManager'a devreder
int SmartHome::addDevice(Device* device) { return devices_.add(device); }
bool SmartHome::removeDevice(DeviceType type, int id) { return devices_.remove(type, id); }
std::vector<Device*> SmartHome::getDevices(DeviceType type) const {
    return devices_.getByType(type);
}

PowerResult SmartHome::powerOn(DeviceType /*type*/, int /*id*/) { return POWER_NOT_FOUND; }
PowerResult SmartHome::powerOff(DeviceType /*type*/, int /*id*/) { return POWER_NOT_FOUND; }

void SmartHome::setMode(ModeType /*mode*/) {}
std::string SmartHome::getModeName() const { return "Normal"; }

void SmartHome::setState(StateType /*state*/) {}
bool SmartHome::previousState() { return false; }
bool SmartHome::nextState() { return false; }
std::string SmartHome::getStateName() const { return "Normal"; }

void SmartHome::setNotificationType(NotificationType /*type*/) {}
bool SmartHome::simulateFailure(DeviceType /*type*/, int /*id*/) { return false; }

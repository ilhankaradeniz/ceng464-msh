// GEÇİCİ İSKELET: Developer 2 bu dosyanın içini dolduracak.
#include "DeviceManager.h"

DeviceManager::DeviceManager() : failureObserver_(NULL) {}
DeviceManager::~DeviceManager() {}

int DeviceManager::add(Device* /*device*/) { return 0; }
bool DeviceManager::remove(DeviceType /*type*/, int /*id*/) { return false; }
Device* DeviceManager::find(DeviceType /*type*/, int /*id*/) const { return NULL; }

std::vector<Device*> DeviceManager::getByType(DeviceType /*type*/) const {
    return std::vector<Device*>();
}

const std::vector<Device*>& DeviceManager::getAll() const { return devices_; }

void DeviceManager::setFailureObserver(DeviceObserver* observer) {
    failureObserver_ = observer;
}

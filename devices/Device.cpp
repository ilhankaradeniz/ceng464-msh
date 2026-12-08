// Device base class'ı (integrator). Somut cihazlar Developer 1'de.
#include <algorithm>
#include "Device.h"

Device::Device(DeviceType type, const std::string& name)
    : id_(0), type_(type), name_(name), on_(false), active_(true) {}

Device::~Device() {}

int Device::getId() const { return id_; }
void Device::setId(int id) { id_ = id; }
DeviceType Device::getType() const { return type_; }
const std::string& Device::getName() const { return name_; }

bool Device::powerOn() {
    if (!active_) {
        return false;            // bozuk cihaz açılmaz
    }
    on_ = true;
    return true;
}

bool Device::powerOff() {
    if (isCritical()) {
        return false;            // Detector ve Alarm kapatılamaz
    }
    on_ = false;
    return true;
}

bool Device::isOn() const { return on_; }
bool Device::isCritical() const { return false; }

void Device::setActive() { active_ = true; }

void Device::setInactive() {
    if (!active_) {
        return;                  // zaten bozuksa tekrar bildirme
    }
    active_ = false;
    notifyFailure();
}

bool Device::isActive() const { return active_; }

void Device::attach(DeviceObserver* observer) {
    if (observer == NULL) {
        return;
    }
    if (std::find(observers_.begin(), observers_.end(), observer) == observers_.end()) {
        observers_.push_back(observer);
    }
}

void Device::detach(DeviceObserver* observer) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer),
                     observers_.end());
}

void Device::notifyFailure() {
    for (std::vector<DeviceObserver*>::size_type i = 0; i < observers_.size(); ++i) {
        observers_[i]->onDeviceFailure(*this);
    }
}

void Device::configure(std::istream& /*in*/, std::ostream& /*out*/) {}

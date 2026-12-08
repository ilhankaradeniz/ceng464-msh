#include <iostream>
#include <sstream>
#include "SmartHome.h"
#include "Mode.h"
#include "StateHistory.h"
#include "FailureNotifier.h"
#include "DeviceFactory.h"
#include "DeviceLabel.h"
#include "Alarm.h"

using namespace std;

SmartHome::SmartHome()
    : mode_(createMode(MODE_NORMAL)),
      states_(new StateHistory()),
      notifier_(new FailureNotifier(cout)) {
    devices_.setFailureObserver(notifier_);

    // Senaryo adım 4: Music System açılışta hazır gelir.
    addDevice(SoundSystemFactory().create());
}

SmartHome::~SmartHome() {
    devices_.setFailureObserver(NULL);   // cihazlar silinmiş observer'ı göstermesin
    delete notifier_;
    delete states_;
    delete mode_;
}

// Status ekranındaki tür sırası (senaryodaki satırlarla aynı)
static const DeviceType kStatusOrder[] = {
    DEV_LIGHT, DEV_CAMERA, DEV_DETECTOR, DEV_TV, DEV_SOUND
};
static const int kStatusOrderCount = sizeof(kStatusOrder) / sizeof(kStatusOrder[0]);

static const char* onOff(bool on) {
    return on ? "on" : "off";
}

// [1] Get Home Status (senaryo adım 4, 12, 16, 18, 20, 24)
string SmartHome::getHomeStatus() const {
    ostringstream out;
    out << "Mode: " << getModeName() << ", State: " << getStateName() << endl;

    // Özet satırı: "Light on, Camera on, ..." (eklenmiş türler)
    bool first = true;
    for (int t = 0; t < kStatusOrderCount; ++t) {
        vector<Device*> group = devices_.getByType(kStatusOrder[t]);
        if (group.empty()) {
            continue;
        }
        bool anyOn = false;
        for (size_t i = 0; i < group.size(); ++i) {
            if (group[i]->isOn()) {
                anyOn = true;
            }
        }
        out << (first ? "" : ", ") << deviceTypeName(kStatusOrder[t]) << " " << onOff(anyOn);
        first = false;
    }
    if (!first) {
        out << endl;
    }

    // Bütün cihazlar
    out << "Devices:" << endl;
    for (int t = 0; t < kStatusOrderCount; ++t) {
        vector<Device*> group = devices_.getByType(kStatusOrder[t]);
        for (size_t i = 0; i < group.size(); ++i) {
            const Device& d = *group[i];
            out << "  " << deviceLabel(d) << ": " << onOff(d.isOn())
                << (d.isActive() ? "" : " INACTIVE") << " - " << d.getInfo() << endl;
        }
    }
    out << "  " << Alarm::getInstance().getInfo() << endl;

    return out.str();
}

// Facade: cihaz işlerini DeviceManager'a devreder
int SmartHome::addDevice(Device* device) {
    if (device == NULL) {
        return 0;       // factory henüz cihaz üretmiyorsa (Dev 1 stub'ları)
    }
    int id = devices_.add(device);
    mode_->applyTo(*device);   // senaryo adım 12: Normal modda yeni ışık açık
    return id;
}

bool SmartHome::removeDevice(DeviceType type, int id) { return devices_.remove(type, id); }
std::vector<Device*> SmartHome::getDevices(DeviceType type) const {
    return devices_.getByType(type);
}

PowerResult SmartHome::powerOn(DeviceType type, int id) {
    Device* device = devices_.find(type, id);
    if (device == NULL) {
        return POWER_NOT_FOUND;
    }
    if (!device->isActive()) {
        return POWER_INACTIVE;     // bozuk cihaz açılmaz
    }
    device->powerOn();
    return POWER_OK;
}

PowerResult SmartHome::powerOff(DeviceType type, int id) {
    Device* device = devices_.find(type, id);
    if (device == NULL) {
        return POWER_NOT_FOUND;
    }
    if (device->isCritical()) {
        return POWER_CRITICAL;     // dedektör kapatılamaz (REQ6)
    }
    device->powerOff();            // bozuk cihaz kapatılabilir (senaryo adım 28)
    return POWER_OK;
}

// [6] Change Mode
void SmartHome::setMode(ModeType mode) {
    Mode* newMode = createMode(mode);
    delete mode_;
    mode_ = newMode;
    mode_->apply(devices_);     // senaryo adım 17, 19
}

string SmartHome::getModeName() const {
    return mode_->getName();
}

// [7] Change State
void SmartHome::setState(StateType state) {
    states_->setState(state);
}

bool SmartHome::previousState() {
    return states_->previous();
}

bool SmartHome::nextState() {
    return states_->next();
}

string SmartHome::getStateName() const {
    return states_->getCurrent().getName();
}

// Arıza bildirimi (REQ9)
void SmartHome::setNotificationType(NotificationType type) {
    notifier_->setType(type);
}

// Senaryo adım 27: cihazı bozar, bildirim observer üzerinden gider.
bool SmartHome::simulateFailure(DeviceType type, int id) {
    Device* device = devices_.find(type, id);
    if (device == NULL) {
        return false;
    }
    device->setInactive();
    return true;
}

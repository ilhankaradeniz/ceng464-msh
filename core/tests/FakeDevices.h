#ifndef MSH_CORE_FAKE_DEVICES_H
#define MSH_CORE_FAKE_DEVICES_H

#include <string>
#include "Device.h"

class FakeDevice : public Device {
public:
    FakeDevice(DeviceType type, const std::string& name) : Device(type, name) {}

    virtual Device* clone() const { return new FakeDevice(type_, name_); }
    virtual std::string getInfo() const { return name_; }
};

// Arıza bildirimlerini sayar: kaç kez ve en son hangi cihaz için çağrıldı.
class RecordingObserver : public DeviceObserver {
public:
    RecordingObserver() : calls(0), lastId(0) {}

    virtual void onDeviceFailure(Device& device) {
        ++calls;
        lastId = device.getId();
    }

    int calls;
    int lastId;
};

#endif
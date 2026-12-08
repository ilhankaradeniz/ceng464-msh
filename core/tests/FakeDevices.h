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

#endif
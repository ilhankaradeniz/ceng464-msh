#include "TV.h"

TV::TV(const std::string& name) : Device(DEV_TV, name) {}

TV::~TV() {}

void TV::resetCopyState() {
    id_ = 0;                // id'yi DeviceManager verecek
    on_ = false;            // yeni cihaz kapalı başlar
    active_ = true;
    observers_.clear();     // observer'ı DeviceManager kendisi bağlar
}

SamsungTV::SamsungTV() : TV("Samsung QE55Q60C") {}

SamsungTV::~SamsungTV() {}

Device* SamsungTV::clone() const {
    SamsungTV* copy = new SamsungTV(*this);
    copy->resetCopyState();
    return copy;
}

std::string SamsungTV::getInfo() const {
    return "Samsung Smart TV";
}

LGTV::LGTV() : TV("LG 55UR78006") {}

LGTV::~LGTV() {}

Device* LGTV::clone() const {
    LGTV* copy = new LGTV(*this);
    copy->resetCopyState();
    return copy;
}

std::string LGTV::getInfo() const {
    return "LG TV";
}
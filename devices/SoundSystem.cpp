#include <sstream>
#include "SoundSystem.h"

SoundSystem::SoundSystem() : Device(DEV_SOUND, "Music System"), volume_(50) {}

SoundSystem::~SoundSystem() {}

int SoundSystem::getVolume() const { return volume_; }

Device* SoundSystem::clone() const {
    SoundSystem* copy = new SoundSystem(*this);   // config birlikte kopyalanır
    copy->id_ = 0;                                // id'yi DeviceManager verecek
    copy->on_ = false;                            // yeni cihaz kapalı başlar
    copy->active_ = true;
    copy->observers_.clear();                     // observer'ı DeviceManager kendisi bağlar
    return copy;
}

std::string SoundSystem::getInfo() const {
    std::ostringstream out;
    out << "Volume: " << volume_ << "%";
    return out.str();
}
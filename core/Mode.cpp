#include "Mode.h"

using namespace std;

// Kamera ve dedektör bütün modlarda açık (belge 2.5).
static bool isAlwaysOn(DeviceType type) {
    return type == DEV_CAMERA || type == DEV_DETECTOR;
}

// ---------------------------------------------------------------------------
// Bütün modlar için ortak kısım
// ---------------------------------------------------------------------------
void Mode::apply(DeviceManager& devices) const {
    const vector<Device*>& all = devices.getAll();
    for (size_t i = 0; i < all.size(); ++i) {
        applyTo(*all[i]);
    }
}

void Mode::applyTo(Device& device) const {
    DeviceType type = device.getType();
    if (isAlwaysOn(type) || isOnFor(type)) {
        device.powerOn();
    } else {
        device.powerOff();
    }
}

// ---------------------------------------------------------------------------
// Her modun kuralı
// ---------------------------------------------------------------------------
bool NormalMode::isOnFor(DeviceType type) const {
    return type == DEV_LIGHT;
}

bool EveningMode::isOnFor(DeviceType /*type*/) const {
    return false;
}

bool PartyMode::isOnFor(DeviceType type) const {
    return type == DEV_LIGHT || type == DEV_SOUND;
}

bool CinemaMode::isOnFor(DeviceType type) const {
    return type == DEV_TV;
}

// ---------------------------------------------------------------------------
Mode* createMode(ModeType type) {
    switch (type) {
    case MODE_NORMAL:  return new NormalMode();
    case MODE_EVENING: return new EveningMode();
    case MODE_PARTY:   return new PartyMode();
    case MODE_CINEMA:  return new CinemaMode();
    }
    return new NormalMode();
}
#include <iostream>
#include "Alarm.h"

// Evdeki tek alarm: Singleton, Device'tan türemez, DeviceManager'a eklenmez (REQ6).
Alarm& Alarm::getInstance() {
    static Alarm instance;
    return instance;
}

Alarm::Alarm() : ringing_(false) {}
Alarm::~Alarm() {}

void Alarm::activate() {
    if (ringing_) {
        return;                 // zaten çalıyorsa tekrar mesaj basma
    }
    ringing_ = true;
    std::cout << "ALARM! The alarm is ringing." << std::endl;
}

void Alarm::deactivate() {
    if (!ringing_) {
        return;
    }
    ringing_ = false;
    std::cout << "The alarm is acknowledged and stopped." << std::endl;
}

bool Alarm::isRinging() const { return ringing_; }

// Status ekranındaki satır. Core bu satırı olduğu gibi basar.
std::string Alarm::getInfo() const {
    return ringing_ ? "Alarm: ringing" : "Alarm: armed";
}
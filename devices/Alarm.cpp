#include <iostream>
#include "Alarm.h"

// Evdeki tek alarm: Singleton, Device'tan türemez, DeviceManager'a eklenmez (REQ6).
Alarm& Alarm::getInstance() {
    static Alarm instance;
    return instance;
}

Alarm::Alarm() : ringing_(false), out_(&std::cout) {}
Alarm::~Alarm() {}

void Alarm::activate() {
    if (ringing_) {
        return;                 // zaten çalıyorsa tekrar mesaj basma
    }
    ringing_ = true;
    *out_ << "ALARM! The alarm is ringing." << std::endl;
}

void Alarm::deactivate() {
    if (!ringing_) {
        return;
    }
    ringing_ = false;
    *out_ << "The alarm is acknowledged and stopped." << std::endl;
}

void Alarm::setOutput(std::ostream& out) { out_ = &out; }

std::string Alarm::getName() const { return "Bosch AMAX 2100"; }

bool Alarm::isRinging() const { return ringing_; }

// Status ekranındaki satır. Core bu satırı olduğu gibi basar.
std::string Alarm::getInfo() const {
    return ringing_ ? "Alarm: ringing" : "Alarm: armed";
}
// GEÇİCİ İSKELET: Developer 1 bu dosyanın içini dolduracak.
#include "Alarm.h"

Alarm& Alarm::getInstance() {
    static Alarm instance;
    return instance;
}

Alarm::Alarm() : ringing_(false) {}
Alarm::~Alarm() {}

void Alarm::activate() {}
void Alarm::deactivate() {}
bool Alarm::isRinging() const { return ringing_; }
std::string Alarm::getInfo() const { return "Alarm"; }

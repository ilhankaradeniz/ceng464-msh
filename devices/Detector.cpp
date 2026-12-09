#include <cstddef>
#include <iostream>
#include "Detector.h"

Detector::Detector(const std::string& name) : Device(DEV_DETECTOR, name) {
    on_ = true;             // dedektör hep açık, kapatılamaz
}

Detector::~Detector() {}

bool Detector::isCritical() const { return true; }
void Detector::resetCopyState() {
    id_ = 0;                // id'yi DeviceManager verecek
    on_ = true;             // dedektör açık kalır
    active_ = true;         // bozuk cihazın kopyası sağlam başlar
    observers_.clear();     // observer'ı DeviceManager kendisi bağlar
}

void Detector::configure(std::istream& in, std::ostream& out) {
    out << "Detector name [" << name_ << "]: ";
    std::string line;
    if (!std::getline(in, line)) {
        return;
    }
    if (!line.empty()) {
        name_ = line;
    }
}

void Detector::setName(const std::string& name) {
    if (!name.empty()) {
        name_ = name;
    }
}

// Adım 10: ad bir kez sorulur, duman ve gaz dedektörüne aynı ad verilir.
void configureDetectorFamily(Device& smoke, Device& gas, std::istream& in, std::ostream& out) {
    smoke.configure(in, out);                       // adı bir kez sorar
    Detector* first = dynamic_cast<Detector*>(&smoke);
    Detector* second = dynamic_cast<Detector*>(&gas);
    if (first != NULL && second != NULL) {
        second->setName(first->getName());
    }
}

SmokeDetector::SmokeDetector(const std::string& name) : Detector(name) {}
SmokeDetector::~SmokeDetector() {}

Device* SmokeDetector::clone() const {
    SmokeDetector* copy = new SmokeDetector(*this);
    copy->resetCopyState();
    return copy;
}

std::string SmokeDetector::getInfo() const {
    return name_ + " (Smoke)";
}

GasDetector::GasDetector(const std::string& name) : Detector(name) {}
GasDetector::~GasDetector() {}

Device* GasDetector::clone() const {
    GasDetector* copy = new GasDetector(*this);
    copy->resetCopyState();
    return copy;
}

std::string GasDetector::getInfo() const {
    return name_ + " (Gas)";
}
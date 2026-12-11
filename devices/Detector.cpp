#include <iostream>
#include "Detector.h"
#include "DeviceFactory.h"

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

// Abstract Factory'nin ürettiği aile tek cihaz olarak tutulur (adım 10).
SmokeGasDetector::SmokeGasDetector(const DetectorFactory& family)
    : Detector("S&G Detector"),
      smoke_(family.createSmokeDetector()),
      gas_(family.createGasDetector()) {
    syncName();
}

// Prototype: iki dedektör de kendi clone()'u ile kopyalanır.
SmokeGasDetector::SmokeGasDetector(const SmokeGasDetector& other)
    : Detector(other),
      smoke_(static_cast<Detector*>(other.smoke_->clone())),
      gas_(static_cast<Detector*>(other.gas_->clone())) {}

SmokeGasDetector::~SmokeGasDetector() {
    delete smoke_;
    delete gas_;
}

const Detector& SmokeGasDetector::getSmokeDetector() const { return *smoke_; }
const Detector& SmokeGasDetector::getGasDetector() const { return *gas_; }

void SmokeGasDetector::syncName() {
    smoke_->setName(name_);
    gas_->setName(name_);
}

void SmokeGasDetector::configure(std::istream& in, std::ostream& out) {
    Detector::configure(in, out);   // "Detector name [S&G Detector]: " bir kez sorulur
    syncName();
}

Device* SmokeGasDetector::clone() const {
    SmokeGasDetector* copy = new SmokeGasDetector(*this);
    copy->resetCopyState();
    return copy;
}

std::string SmokeGasDetector::getInfo() const {
    return name_ + " (Smoke + Gas)";
}

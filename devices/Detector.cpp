#include <iostream>
#include "Detector.h"
#include "DeviceFactory.h"

Detector::Detector(const std::string& brandModel, const std::string& label)
    : Device(DEV_DETECTOR, brandModel), label_(label) {
    on_ = true;             // dedektör hep açık, kapatılamaz
}

Detector::~Detector() {}

bool Detector::isCritical() const { return true; }
void Detector::resetCopyState() {
    id_ = 0;                // id'yi DeviceManager verecek
    on_ = true;             // dedektör açık kalır
    active_ = true;         // bozuk cihazın kopyası sağlam başlar
    observers_.clear();     // observer'ı DeviceManager kendisi bağlar
    resetSensorCopy();      // listener'ı akışlar kendisi bağlar
}

bool Detector::raise(SensorEvent event) {
    if (!active_) {
        return false;       // bozuk dedektör algılamaz
    }
    trigger(*this, event);
    return true;
}

void Detector::configure(std::istream& in, std::ostream& out) {
    out << "Detector name [" << label_ << "]: ";
    std::string line;
    if (!std::getline(in, line)) {
        return;
    }
    setLabel(line);         // boş satır mevcut adı korur
}

const std::string& Detector::getLabel() const { return label_; }

void Detector::setLabel(const std::string& label) {
    if (!label.empty()) {
        label_ = label;
    }
}

SmokeDetector::SmokeDetector(const std::string& brandModel, const std::string& label)
    : Detector(brandModel, label) {}
SmokeDetector::~SmokeDetector() {}

Device* SmokeDetector::clone() const {
    SmokeDetector* copy = new SmokeDetector(*this);
    copy->resetCopyState();
    return copy;
}

bool SmokeDetector::detectSmoke() { return raise(SENSOR_SMOKE); }

std::string SmokeDetector::getInfo() const {
    return label_ + " (Smoke)";
}

GasDetector::GasDetector(const std::string& brandModel, const std::string& label)
    : Detector(brandModel, label) {}
GasDetector::~GasDetector() {}

Device* GasDetector::clone() const {
    GasDetector* copy = new GasDetector(*this);
    copy->resetCopyState();
    return copy;
}

bool GasDetector::detectGas() { return raise(SENSOR_GAS); }

std::string GasDetector::getInfo() const {
    return label_ + " (Gas)";
}

// Abstract Factory'nin ürettiği aile tek cihaz olarak tutulur (adım 10).
SmokeGasDetector::SmokeGasDetector(const DetectorFactory& family)
    : Detector("", "S&G Detector"),
      smoke_(family.createSmokeDetector()),
      gas_(family.createGasDetector()) {
    name_ = smoke_->getName() + " + " + gas_->getName();   // marka-model aileden gelir
    syncLabel();
    listenToParts();
}

// Prototype: iki dedektör de kendi clone()'u ile kopyalanır.
SmokeGasDetector::SmokeGasDetector(const SmokeGasDetector& other)
    : Detector(other),
      SensorListener(),
      smoke_(static_cast<SmokeDetector*>(other.smoke_->clone())),
      gas_(static_cast<GasDetector*>(other.gas_->clone())) {
    listenToParts();        // kopyanın parçaları kopyaya haber verir
}

SmokeGasDetector::~SmokeGasDetector() {
    delete smoke_;
    delete gas_;
}

const SmokeDetector& SmokeGasDetector::getSmokeDetector() const { return *smoke_; }
const GasDetector& SmokeGasDetector::getGasDetector() const { return *gas_; }

void SmokeGasDetector::listenToParts() {
    smoke_->addSensorListener(this);
    gas_->addSensorListener(this);
}

// Bozuksa algılamaz. Algılama parçada olur, olay onSensorEvent ile bu cihaza gelir.
bool SmokeGasDetector::detectSmoke() { return active_ && smoke_->detectSmoke(); }
bool SmokeGasDetector::detectGas() { return active_ && gas_->detectGas(); }

void SmokeGasDetector::onSensorEvent(Device& /*sensor*/, SensorEvent event) {
    trigger(*this, event);  // listener'lar core'daki cihazı (bu nesneyi) görür
}

void SmokeGasDetector::resetTrigger() {
    Detector::resetTrigger();
    smoke_->resetTrigger();
    gas_->resetTrigger();
}

void SmokeGasDetector::syncLabel() {
    smoke_->setLabel(label_);
    gas_->setLabel(label_);
}

void SmokeGasDetector::configure(std::istream& in, std::ostream& out) {
    Detector::configure(in, out);   // "Detector name [S&G Detector]: " bir kez sorulur
    syncLabel();
}

Device* SmokeGasDetector::clone() const {
    SmokeGasDetector* copy = new SmokeGasDetector(*this);
    copy->resetCopyState();
    return copy;
}

std::string SmokeGasDetector::getInfo() const {
    return label_ + " (Smoke + Gas)";
}

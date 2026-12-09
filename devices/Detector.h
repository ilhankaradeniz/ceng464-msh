#ifndef MSH_DETECTOR_H
#define MSH_DETECTOR_H

#include <iosfwd>
#include <string>
#include "Device.h"

// Dedektör base class. Kritik cihazdır (REQ6): isCritical() true döner, bu yüzden
// Device::powerOff() false döner ve dedektör kapatılamaz. Dedektör açık başlar.

class Detector : public Device {
public:
    virtual ~Detector();

    virtual bool isCritical() const;
    virtual void configure(std::istream& in, std::ostream& out);
    void setName(const std::string& name);

protected:
    explicit Detector(const std::string& name);

    // Prototype yardımcısı: kopyanın id ve observer durumunu sıfırlar, dedektör açık kalır.
    void resetCopyState();
};

class SmokeDetector : public Detector {
public:
    explicit SmokeDetector(const std::string& name = "S&G Detector");
    virtual ~SmokeDetector();

    virtual Device* clone() const;

    // Sadece cihaza özel bilgi: "S&G Detector (Smoke)".
    virtual std::string getInfo() const;
};

class GasDetector : public Detector {
public:
    explicit GasDetector(const std::string& name = "S&G Detector");
    virtual ~GasDetector();

    virtual Device* clone() const;
    virtual std::string getInfo() const;
};

void configureDetectorFamily(Device& smoke, Device& gas, std::istream& in, std::ostream& out);
#endif
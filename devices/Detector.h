#ifndef MSH_DETECTOR_H
#define MSH_DETECTOR_H

#include <iosfwd>
#include <string>
#include "Device.h"

class DetectorFactory;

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

// Duman ve gaz dedektörü birlikte satılır (ödev 2.4): ayrı sınıflardır, Abstract Factory
// ile aile olarak üretilir ve sisteme bu tek cihaz olarak eklenir (senaryo adım 10:
// "Smoke and Gas Detector added.", status'ta tek satır). Tür DEV_DETECTOR, kritik, hep açık.
class SmokeGasDetector : public Detector {
public:
    // İki dedektörü verilen aileden üretir ve sahiplenir.
    explicit SmokeGasDetector(const DetectorFactory& family);
    virtual ~SmokeGasDetector();

    const Detector& getSmokeDetector() const;
    const Detector& getGasDetector() const;

    // Adı bir kez sorar, iki dedektöre de aynı adı verir.
    virtual void configure(std::istream& in, std::ostream& out);

    // Prototype: iki dedektörü de kopyalar.
    virtual Device* clone() const;

    // "S&G Detector (Smoke + Gas)"
    virtual std::string getInfo() const;

private:
    SmokeGasDetector(const SmokeGasDetector& other);   // sadece clone() kullanır
    SmokeGasDetector& operator=(const SmokeGasDetector&);

    void syncName();

    Detector* smoke_;
    Detector* gas_;
};

#endif

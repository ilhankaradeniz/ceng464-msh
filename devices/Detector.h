#ifndef MSH_DETECTOR_H
#define MSH_DETECTOR_H

#include <iosfwd>
#include <string>
#include "Device.h"
#include "Sensor.h"

class DetectorFactory;

// Dedektör base class. Kritik cihazdır (REQ6): isCritical() true döner, bu yüzden
// Device::powerOff() false döner ve dedektör kapatılamaz. Dedektör açık başlar.
// Sensördür: algılama olunca listener'lara haber verir (adım 25, REQ14).
// Device::getName() marka ve modeli döndürür (ödev 2.4); kullanıcının verdiği ad
// (adım 10: "S&G Detector") ayrı tutulur: getLabel().
class Detector : public Device, public Sensor {
public:
    virtual ~Detector();

    virtual bool isCritical() const;
    virtual void configure(std::istream& in, std::ostream& out);

    const std::string& getLabel() const;
    void setLabel(const std::string& label);

protected:
    Detector(const std::string& brandModel, const std::string& label);

    // Prototype yardımcısı: kopyanın id, observer ve sensör durumunu sıfırlar, dedektör açık kalır.
    void resetCopyState();

    // Bozuk dedektör algılamaz (false döner). Algılarsa olayı listener'lara gönderir.
    bool raise(SensorEvent event);

    std::string label_;
};

class SmokeDetector : public Detector {
public:
    explicit SmokeDetector(const std::string& brandModel,
                           const std::string& label = "S&G Detector");
    virtual ~SmokeDetector();

    virtual Device* clone() const;

    // Adım 25: yüksek seviyede duman algılandı (SENSOR_SMOKE).
    bool detectSmoke();

    // Sadece cihaza özel bilgi: "S&G Detector (Smoke)" (label + tür).
    virtual std::string getInfo() const;
};

class GasDetector : public Detector {
public:
    explicit GasDetector(const std::string& brandModel,
                         const std::string& label = "S&G Detector");
    virtual ~GasDetector();

    virtual Device* clone() const;

    // Gaz algılandı (SENSOR_GAS).
    bool detectGas();

    virtual std::string getInfo() const;
};

// Duman ve gaz dedektörü birlikte satılır (ödev 2.4): ayrı sınıflardır, Abstract Factory
// ile aile olarak üretilir ve sisteme bu tek cihaz olarak eklenir (senaryo adım 10:
// "Smoke and Gas Detector added.", status'ta tek satır). Tür DEV_DETECTOR, kritik, hep açık.
class SmokeGasDetector : public Detector, private SensorListener {
public:
    // İki dedektörü verilen aileden üretir ve sahiplenir. Marka-model ailenin
    // ürünlerinden gelir: "Kidde 29HD + Kidde KN-COEG-3".
    explicit SmokeGasDetector(const DetectorFactory& family);
    virtual ~SmokeGasDetector();

    const SmokeDetector& getSmokeDetector() const;
    const GasDetector& getGasDetector() const;

    // Algılama içerideki dedektörde olur, olay bu cihaz adına listener'lara iletilir
    // (core'da kayıtlı olan bu cihazdır: "Smoke and Gas Detector 1").
    bool detectSmoke();
    bool detectGas();

    // İçerideki iki dedektörün de tetiklenme durumunu sıfırlar.
    virtual void resetTrigger();

    // Adı (label) bir kez sorar, iki dedektöre de aynı adı verir.
    virtual void configure(std::istream& in, std::ostream& out);

    // Prototype: iki dedektörü de kopyalar.
    virtual Device* clone() const;

    // "S&G Detector (Smoke + Gas)"
    virtual std::string getInfo() const;

private:
    SmokeGasDetector(const SmokeGasDetector& other);   // sadece clone() kullanır
    SmokeGasDetector& operator=(const SmokeGasDetector&);

    void syncLabel();
    void listenToParts();
    virtual void onSensorEvent(Device& sensor, SensorEvent event);

    SmokeDetector* smoke_;
    GasDetector* gas_;
};

#endif

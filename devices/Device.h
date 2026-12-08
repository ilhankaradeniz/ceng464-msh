#ifndef MSH_DEVICE_H
#define MSH_DEVICE_H

#include <iosfwd>
#include <string>
#include <vector>

// Cihaz türleri: id'ler her tür için ayrı sayılır (Light 1, TV 1, ...)
enum DeviceType {
    DEV_LIGHT,
    DEV_CAMERA,
    DEV_TV,
    DEV_DETECTOR,
    DEV_SOUND,
    DEV_ALARM
};

class Device;

// Observer arayüzü: cihaz bozulunca haber alacak sınıflar bunu uygular (Dev 2)
class DeviceObserver {
public:
    virtual ~DeviceObserver() {}
    virtual void onDeviceFailure(Device& device) = 0;
};

// Tüm cihazların base class'ı (Dev 1 uygular)
class Device {
public:
    Device(DeviceType type, const std::string& name);
    virtual ~Device();

    // Kimlik
    int getId() const;
    void setId(int id);              // sadece DeviceManager çağırır
    DeviceType getType() const;
    const std::string& getName() const;

    // Güç (REQ6). Kritik cihaz kapatılamaz: powerOff() false döner
    virtual bool powerOn(); //powerOn(): cihaz INACTIVE ise acilmaz, false doner
    virtual bool powerOff(); //powerof(): kritik cihaz kapatilamaz (alarm vb), false doner
			    // bozuk cihaz kapatilabilir
    bool isOn() const;
    virtual bool isCritical() const; // Detector ve Alarm true döner

    // Arıza durumu. setInactive() observer'lara haber verir
   //bozulma cihazin acik/kapali durumunu degistirmez.
    void setActive();
    void setInactive();
    bool isActive() const;

    // Observer kaydı
    void attach(DeviceObserver* observer);
    void detach(DeviceObserver* observer);

    // Prototype (REQ10): cihazı config'iyle birlikte kopyalar
    virtual Device* clone() const = 0;

    // config i kullaniciya sorar (senaryo step5, 7, 10)
    virtual void configure(std::istream& in, std::ostream& out);

    // Status ekranında görünen satır
    virtual std::string getInfo() const = 0;

protected:
    void notifyFailure();

    int id_;
    DeviceType type_;
    std::string name_;
    bool on_;
    bool active_;
    std::vector<DeviceObserver*> observers_;
};

#endif

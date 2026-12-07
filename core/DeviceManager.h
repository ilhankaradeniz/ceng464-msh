#ifndef MSH_DEVICE_MANAGER_H
#define MSH_DEVICE_MANAGER_H

#include <map>
#include <vector>
#include "Device.h"

// Cihazları saklar, id atar, bulur ve siler (Dev 2 uygular).
// Cihazların sahibi DeviceManager'dır: remove() ve destructor onları delete eder.
class DeviceManager {
public:
    DeviceManager();
    ~DeviceManager();

    // Cihazı ekler, türüne göre yeni bir id verir ve bu id'yi döndürür.
    // Id'ler her tür için ayrı sayılır ve sadece artar.
    // Silinen id tekrar kullanılmaz (senaryo adım 30: "Light 11").
    int add(Device* device);

    // Cihazı bulursa delete eder ve true döner, bulamazsa false döner.
    bool remove(DeviceType type, int id);

    // Cihazı döndürür, bulamazsa NULL döner.
    Device* find(DeviceType type, int id) const;

    // Bir türün cihazlarını eklenme sırasıyla döndürür.
    // Pointer'lar DeviceManager'a aittir, çağıran taraf delete etmemeli.
    std::vector<Device*> getByType(DeviceType type) const;
    const std::vector<Device*>& getAll() const;

    // Arıza observer'ı: add() her yeni cihaza bunu attach eder.
    void setFailureObserver(DeviceObserver* observer);

private:
    // Kopyalama yasak: iki DeviceManager aynı cihazları delete etmesin.
    DeviceManager(const DeviceManager&);
    DeviceManager& operator=(const DeviceManager&);

    std::vector<Device*> devices_;
    std::map<DeviceType, int> lastId_;
    DeviceObserver* failureObserver_;
};

#endif

#ifndef MSH_DEVICE_FACTORY_H
#define MSH_DEVICE_FACTORY_H

#include "Device.h"

// Factory Method: her cihaz türü için bir factory (Dev 1 uygular).
// create() yeni bir cihaz döndürür, sahipliği çağırana geçer.
class DeviceFactory {
public:
    virtual ~DeviceFactory() {}
    virtual Device* create() const = 0;
};

class LightFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

// Çin ışığı: farklı konnektör, Adapter ile Device'a uyarlanır (senaryo adım 30)
class ChinaLightFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

class CameraFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

class SamsungTVFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

class LGTVFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

class SoundSystemFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

// Abstract Factory: duman ve gaz dedektörü aynı aileden birlikte üretilir.
class DetectorFactory {
public:
    virtual ~DetectorFactory() {}
    virtual Device* createSmokeDetector() const = 0;
    virtual Device* createGasDetector() const = 0;
};

class SmokeGasDetectorFactory : public DetectorFactory {
public:
    virtual Device* createSmokeDetector() const;
    virtual Device* createGasDetector() const;
};

#endif

#ifndef MSH_DEVICE_FACTORY_H
#define MSH_DEVICE_FACTORY_H

#include "Device.h"

class Detector;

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
    virtual Detector* createSmokeDetector() const = 0;
    virtual Detector* createGasDetector() const = 0;
};

class SmokeGasDetectorFactory : public DetectorFactory {
public:
    virtual Detector* createSmokeDetector() const;
    virtual Detector* createGasDetector() const;
};

// Menüdeki (D)etector: aileyi SmokeGasDetectorFactory ile üretir ve tek cihaz
// (SmokeGasDetector) olarak döndürür. ui diğer factory'ler gibi create() çağırır.
class DetectorSystemFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

#endif

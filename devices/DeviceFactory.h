#ifndef MSH_DEVICE_FACTORY_H
#define MSH_DEVICE_FACTORY_H

#include "Device.h"

class SmokeDetector;
class GasDetector;

// Factory Method: her cihaz türü için bir factory (Dev 1 uygular).
// create() yeni bir cihaz döndürür, sahipliği çağırana geçer.
class DeviceFactory {
public:
    virtual ~DeviceFactory() {}
    virtual Device* create() const = 0;
};

// Işık markaları (ödev 2.4: marka alt sınıfları, ad = marka + model)
class PhilipsLightFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

class OsramLightFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

// Menüdeki (L)ight: senaryo adım 5 marka sormaz, varsayılan Philips'tir.
class LightFactory : public PhilipsLightFactory {};

// Çin ışığı: farklı konnektör, Adapter ile Device'a uyarlanır (senaryo adım 30)
class ChinaLightFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

// Kamera markaları (ödev 2.4: her base class için en az iki alt sınıf)
class HikvisionCameraFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

class XiaomiCameraFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

// Menüdeki (C)amera: senaryo adım 7 marka sormaz, varsayılan Hikvision'dır.
class CameraFactory : public HikvisionCameraFactory {};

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
    virtual SmokeDetector* createSmokeDetector() const = 0;
    virtual GasDetector* createGasDetector() const = 0;
};

class SmokeGasDetectorFactory : public DetectorFactory {
public:
    virtual SmokeDetector* createSmokeDetector() const;
    virtual GasDetector* createGasDetector() const;
};

// Menüdeki (D)etector: aileyi SmokeGasDetectorFactory ile üretir ve tek cihaz
// (SmokeGasDetector) olarak döndürür. ui diğer factory'ler gibi create() çağırır.
class DetectorSystemFactory : public DeviceFactory {
public:
    virtual Device* create() const;
};

#endif

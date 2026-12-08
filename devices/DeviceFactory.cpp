// GEÇİCİ İSKELET: Developer 1 bu dosyanın içini dolduracak.
// Şimdilik her factory NULL döndürür.
#include "DeviceFactory.h"

Device* LightFactory::create() const { return NULL; }
Device* ChinaLightFactory::create() const { return NULL; }
Device* CameraFactory::create() const { return NULL; }
Device* SamsungTVFactory::create() const { return NULL; }
Device* LGTVFactory::create() const { return NULL; }
Device* SoundSystemFactory::create() const { return NULL; }

Device* SmokeGasDetectorFactory::createSmokeDetector() const { return NULL; }
Device* SmokeGasDetectorFactory::createGasDetector() const { return NULL; }

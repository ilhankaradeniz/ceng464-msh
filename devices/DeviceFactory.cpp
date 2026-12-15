#include "DeviceFactory.h"
#include "Light.h"
#include "Camera.h"
#include "TV.h"
#include "SoundSystem.h"
#include "Detector.h"
#include "ChinaLight.h"
#include "ChinaLightAdapter.h"

Device* PhilipsLightFactory::create() const { return new PhilipsLight("Chandelier", "White", 80); } //Senaryo adım 5 varsayılanları: Chandelier, White, 80%
Device* OsramLightFactory::create() const { return new OsramLight("Chandelier", "White", 80); }
Device* HikvisionCameraFactory::create() const { return new HikvisionCamera(); } //Senaryo adım 7 varsayılanları: motion detection ON, FPS 24, night vision Yes
Device* XiaomiCameraFactory::create() const { return new XiaomiCamera(); }
Device* SamsungTVFactory::create() const { return new SamsungTV(); }
Device* LGTVFactory::create() const { return new LGTV(); }
Device* SoundSystemFactory::create() const { return new SoundSystem(); }
SmokeDetector* SmokeGasDetectorFactory::createSmokeDetector() const { return new SmokeDetector("Kidde 29HD"); }  // Abstract Factory: duman ve gaz dedektörü aynı aileden
GasDetector* SmokeGasDetectorFactory::createGasDetector() const { return new GasDetector("Kidde KN-COEG-3"); }      //(adım 10 varsayılan adı: S&G Detector)
Device* DetectorSystemFactory::create() const { return new SmokeGasDetector(SmokeGasDetectorFactory()); } // adım 10: tek "Smoke and Gas Detector"
Device* ChinaLightFactory::create() const { return new ChinaLightAdapter("Chandelier", "White", 80); } ////ChinaLightAdapter ile Light arayüzüne uyarlanır (varsayılanlar normal ışıkla aynı)

#include "DeviceFactory.h"
#include "Light.h"
#include "Camera.h"
#include "TV.h"
#include "SoundSystem.h"

Device* LightFactory::create() const { return new Light("Chandelier", "White", 80); } //Senaryo adım 5 varsayılanları: Chandelier, White, 80%
Device* ChinaLightFactory::create() const { return NULL; }
Device* CameraFactory::create() const { return new Camera("Camera", true, 24, true); } //Senaryo adım 7 varsayılanları: motion detection ON, FPS 24, night vision Yes
Device* SamsungTVFactory::create() const { return new SamsungTV(); }
Device* LGTVFactory::create() const { return new LGTV(); }
Device* SoundSystemFactory::create() const { return new SoundSystem(); }

Device* SmokeGasDetectorFactory::createSmokeDetector() const { return NULL; }
Device* SmokeGasDetectorFactory::createGasDetector() const { return NULL; }
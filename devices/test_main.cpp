// devices modülünün testleri (Developer 1).
// Hata varsa program 1 döndürür, böylece CI testi kırmızıya çevirir.
#include <iostream>
#include <sstream>
#include <string>
#include "Alarm.h"
#include "Camera.h"
#include "ChinaLightAdapter.h"
#include "Detector.h"
#include "Device.h"
#include "DeviceFactory.h"
#include "Light.h"
#include "Sensor.h"
#include "SoundSystem.h"
#include "TV.h"

static int g_checks = 0;
static int g_failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        ++g_checks;                                                          \
        if (!(cond)) {                                                       \
            ++g_failures;                                                    \
            std::cout << "  HATA satir " << __LINE__ << ": " #cond << std::endl; \
        }                                                                    \
    } while (0)

// Arıza bildirimini sayan observer (Observer pattern, REQ9)
class CountingObserver : public DeviceObserver {
public:
    CountingObserver() : count(0) {}
    virtual void onDeviceFailure(Device&) { ++count; }
    int count;
};

// Sensör olaylarını kaydeden listener (ui'deki akışların yerine)
class RecordingListener : public SensorListener {
public:
    RecordingListener() : count(0), last(NULL), event(SENSOR_MOTION) {}
    virtual void onSensorEvent(Device& sensor, SensorEvent e) {
        ++count;
        last = &sensor;
        event = e;
    }
    int count;
    Device* last;
    SensorEvent event;
};

// Soru metinlerini testte göstermemek için çıktıyı yutar
static void configureWith(Device& device, const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    device.configure(in, out);
}

static void testLight() {
    std::cout << "[devices] Light" << std::endl;
    PhilipsLight light("Chandelier", "White", 80);
    CHECK(light.getType() == DEV_LIGHT);
    CHECK(light.getName() == "Philips Hue White A60");   // marka + model (ödev 2.4)
    CHECK(light.getLabel() == "Chandelier");              // kullanıcının verdiği ad (adım 5)
    CHECK(light.getInfo() == "Chandelier, White, 80%");
    CHECK(!light.isOn());

    // Prototype (REQ10): Light 1 -> Light 2..10
    light.setId(1);
    light.powerOn();
    Device* copy = light.clone();
    CHECK(copy != NULL);
    CHECK(copy->getInfo() == light.getInfo());
    CHECK(copy->getName() == "Philips Hue White A60");
    CHECK(dynamic_cast<PhilipsLight*>(copy) != NULL);    // kopya aynı markadan
    CHECK(copy->getId() == 0);
    CHECK(!copy->isOn());
    CHECK(light.isOn() && light.getId() == 1);   // orijinal etkilenmez
    delete copy;

    // configure: boş satır varsayılanı korur, geçersiz değer tekrar sorulur
    configureWith(light, "Lamp\n\n150\nabc\n55\n");
    CHECK(light.getInfo() == "Lamp, White, 55%");
    CHECK(light.getName() == "Philips Hue White A60");   // ad değişince marka-model değişmez
    configureWith(light, "");                    // giriş biterse değişmez
    CHECK(light.getInfo() == "Lamp, White, 55%");

    // illum "80%" biçiminde de girilebilir
    configureWith(light, "\n\n80%\n");
    CHECK(light.getIllum() == 80);
    configureWith(light, "\n\n%\n30\n");         // tek başına "%" geçersiz
    CHECK(light.getIllum() == 30);

    // Bozuk ışık açılmaz ama kapatılabilir (adım 27, 28)
    light.setInactive();
    CHECK(!light.isActive());
    CHECK(light.powerOff());
    CHECK(!light.powerOn());

    // Bozuk cihazın kopyası sağlam başlar, orijinal bozuk kalır
    Device* fresh = light.clone();
    CHECK(fresh->isActive());
    CHECK(!light.isActive());
    delete fresh;
}

// Işık markaları (ödev 2.4): menüdeki (L)ight varsayılan Philips'tir
static void testLightBrands() {
    std::cout << "[devices] Light markalari" << std::endl;
    Device* philips = LightFactory().create();
    Device* osram = OsramLightFactory().create();
    CHECK(dynamic_cast<PhilipsLight*>(philips) != NULL);
    CHECK(dynamic_cast<OsramLight*>(osram) != NULL);
    CHECK(philips->getName() == "Philips Hue White A60");
    CHECK(osram->getName() == "Osram LED Star A60");
    CHECK(philips->getInfo() == "Chandelier, White, 80%");   // adım 5 varsayılanları
    CHECK(osram->getInfo() == philips->getInfo());
    Device* copy = osram->clone();
    CHECK(dynamic_cast<OsramLight*>(copy) != NULL && copy->getName() == osram->getName());
    delete copy;
    delete osram;
    delete philips;
}

static void testCamera() {
    std::cout << "[devices] Camera" << std::endl;
    CameraFactory factory;
    Device* camera = factory.create();
    CHECK(camera != NULL);
    CHECK(camera->getType() == DEV_CAMERA);
    CHECK(camera->getInfo() == "Motion detection: ON, FPS: 24, Night vision: Yes");

    configureWith(*camera, "off\n500\nmaybe\n60\nno\n");
    CHECK(camera->getInfo() == "Motion detection: OFF, FPS: 60, Night vision: No");

    // Camera 1 -> Camera 2..4 (adım 8)
    camera->setId(1);
    Device* copy = camera->clone();
    CHECK(copy->getInfo() == camera->getInfo());
    CHECK(copy->getId() == 0 && !copy->isOn());
    CHECK(!camera->isCritical());
    delete copy;
    delete camera;
}

// Ödev 2.4: base class'tan en az iki alt sınıf, ad marka + model
static void testCameraBrands() {
    std::cout << "[devices] Camera markalari" << std::endl;
    HikvisionCameraFactory hikvision;
    XiaomiCameraFactory xiaomi;
    CameraFactory menuDefault;
    Device* a = hikvision.create();
    Device* b = xiaomi.create();
    Device* c = menuDefault.create();
    CHECK(dynamic_cast<HikvisionCamera*>(a) != NULL);
    CHECK(dynamic_cast<XiaomiCamera*>(b) != NULL);
    CHECK(dynamic_cast<HikvisionCamera*>(c) != NULL);    // menüdeki (C) varsayılanı
    CHECK(a->getName() == "Hikvision DS-2CD1043");
    CHECK(b->getName() == "Xiaomi C200");
    CHECK(b->getType() == DEV_CAMERA);
    CHECK(b->getInfo() == "Motion detection: ON, FPS: 24, Night vision: Yes");
    Device* copy = b->clone();
    CHECK(dynamic_cast<XiaomiCamera*>(copy) != NULL);    // klon aynı marka
    delete copy;
    delete a;
    delete b;
    delete c;
}

// Adım 26: tetikleyici kameranın kendisinde
static void testMotionSensor() {
    std::cout << "[devices] Hareket algilama" << std::endl;
    HikvisionCamera camera;
    RecordingListener listener;
    camera.addSensorListener(&listener);
    camera.addSensorListener(&listener);          // aynı listener iki kez eklenmez

    CHECK(!camera.detectMotion());                // kapalı kamera algılamaz
    CHECK(listener.count == 0 && !camera.isTriggered());

    camera.powerOn();
    CHECK(camera.detectMotion());
    CHECK(listener.count == 1);
    CHECK(listener.last == &camera && listener.event == SENSOR_MOTION);
    CHECK(camera.isTriggered());
    camera.resetTrigger();
    CHECK(!camera.isTriggered());

    configureWith(camera, "off\n\n\n");          // motion detection OFF
    CHECK(!camera.detectMotion() && listener.count == 1);
    configureWith(camera, "on\n\n\n");

    // Kopya listener'sız ve tetiklenmemiş başlar
    camera.detectMotion();
    Device* copy = camera.clone();
    Camera* copyCamera = dynamic_cast<Camera*>(copy);
    CHECK(copyCamera != NULL && !copyCamera->isTriggered());
    if (copyCamera != NULL) {
        copyCamera->powerOn();
        int before = listener.count;
        CHECK(copyCamera->detectMotion() && listener.count == before);
    }
    delete copy;

    camera.setInactive();                          // bozuk kamera algılamaz
    CHECK(!camera.detectMotion());
    camera.setActive();
    camera.removeSensorListener(&listener);
    int before = listener.count;
    camera.detectMotion();
    CHECK(listener.count == before);               // çıkarılan listener haber almaz
}

static void testTV() {
    std::cout << "[devices] TV" << std::endl;
    SamsungTVFactory samsungFactory;
    LGTVFactory lgFactory;
    Device* samsung = samsungFactory.create();
    Device* lg = lgFactory.create();
    CHECK(samsung != NULL && lg != NULL);
    CHECK(samsung->getType() == DEV_TV && lg->getType() == DEV_TV);
    CHECK(samsung->getName() == "Samsung QE55Q60C");   // marka + model (ödev 2.4)
    CHECK(lg->getName() == "LG 55UR78006");
    CHECK(samsung->getInfo() == "Samsung Smart TV");
    CHECK(lg->getInfo() == "LG TV");
    CHECK(dynamic_cast<SamsungTV*>(samsung) != NULL);
    CHECK(dynamic_cast<LGTV*>(lg) != NULL);

    samsung->setId(1);
    samsung->powerOn();
    Device* copy = samsung->clone();
    CHECK(dynamic_cast<SamsungTV*>(copy) != NULL);   // klon aynı alt sınıf
    CHECK(copy->getId() == 0 && !copy->isOn());
    CHECK(samsung->powerOff() && !samsung->isOn());  // TV kapatılabilir
    delete copy;
    delete samsung;
    delete lg;
}

static void testSoundSystem() {
    std::cout << "[devices] SoundSystem" << std::endl;
    SoundSystemFactory factory;
    Device* sound = factory.create();
    CHECK(sound != NULL);
    CHECK(sound->getType() == DEV_SOUND);
    CHECK(sound->getName() == "Sony MHC-V13");
    CHECK(!sound->isOn());
    CHECK(sound->powerOn() && sound->isOn());
    CHECK(sound->powerOff() && !sound->isOn());
    CHECK(!sound->isCritical());
    Device* copy = sound->clone();
    CHECK(copy->getType() == DEV_SOUND && !copy->isOn());
    delete copy;
    delete sound;
}

static void testDetectors() {
    std::cout << "[devices] Detector" << std::endl;
    // Abstract Factory: aynı aileden duman ve gaz dedektörü (adım 10)
    SmokeGasDetectorFactory factory;
    DetectorFactory& family = factory;
    Device* smoke = family.createSmokeDetector();
    Device* gas = family.createGasDetector();
    CHECK(smoke != NULL && gas != NULL);
    CHECK(smoke->getType() == DEV_DETECTOR && gas->getType() == DEV_DETECTOR);
    CHECK(smoke->getInfo() == "S&G Detector (Smoke)");
    CHECK(gas->getInfo() == "S&G Detector (Gas)");
    CHECK(smoke->getName() == "Kidde 29HD");              // marka + model (ödev 2.4)
    CHECK(gas->getName() == "Kidde KN-COEG-3");

    // REQ6: kritik, açık başlar, kapatılamaz
    CHECK(smoke->isCritical() && gas->isCritical());
    CHECK(smoke->isOn() && gas->isOn());
    CHECK(!smoke->powerOff() && smoke->isOn());
    CHECK(!gas->powerOff() && gas->isOn());

    configureWith(*smoke, "Kitchen\n");
    CHECK(smoke->getInfo() == "Kitchen (Smoke)");
    CHECK(smoke->getName() == "Kidde 29HD");              // ad değişince marka-model değişmez
    configureWith(*gas, "\n");
    CHECK(gas->getInfo() == "S&G Detector (Gas)");

    smoke->setId(3);
    Device* copy = smoke->clone();
    CHECK(copy->getId() == 0 && copy->isOn() && copy->isCritical());
    CHECK(copy->isActive());
    CHECK(copy->getInfo() == "Kitchen (Smoke)");
    delete copy;

    // Bozuk dedektörün kopyası sağlam başlar
    smoke->setInactive();
    copy = smoke->clone();
    CHECK(copy->isActive() && !smoke->isActive());
    delete copy;

    delete smoke;
    delete gas;
}

// Adım 10: menüden (D)etector, quantity 1 -> tek "Smoke and Gas Detector"
static void testSmokeGasDetector() {
    std::cout << "[devices] SmokeGasDetector" << std::endl;
    DetectorSystemFactory factory;
    Device* device = factory.create();
    CHECK(device != NULL);
    SmokeGasDetector* detector = dynamic_cast<SmokeGasDetector*>(device);
    CHECK(detector != NULL);
    if (detector == NULL) {
        delete device;
        return;
    }
    CHECK(device->getType() == DEV_DETECTOR);     // core'da tek "Smoke and Gas Detector 1"
    CHECK(device->getName() == "Kidde 29HD + Kidde KN-COEG-3");   // aileden gelen marka-model
    CHECK(detector->getLabel() == "S&G Detector");
    CHECK(device->getInfo() == "S&G Detector (Smoke + Gas)");

    // İçinde aileden üretilmiş iki ayrı sınıf var (ödev 2.4)
    CHECK(dynamic_cast<const SmokeDetector*>(&detector->getSmokeDetector()) != NULL);
    CHECK(dynamic_cast<const GasDetector*>(&detector->getGasDetector()) != NULL);

    // REQ6: kritik, açık başlar, kapatılamaz
    CHECK(device->isCritical() && device->isOn());
    CHECK(!device->powerOff() && device->isOn());

    // Ad bir kez sorulur, iki dedektör de aynı adı alır
    std::istringstream in("Hall\n");
    std::ostringstream out;
    device->configure(in, out);
    CHECK(out.str() == "Detector name [S&G Detector]: ");
    CHECK(device->getInfo() == "Hall (Smoke + Gas)");
    CHECK(detector->getSmokeDetector().getInfo() == "Hall (Smoke)");
    CHECK(detector->getGasDetector().getInfo() == "Hall (Gas)");
    configureWith(*device, "\n");                // boş satır adı korur
    CHECK(detector->getLabel() == "Hall");
    CHECK(device->getName() == "Kidde 29HD + Kidde KN-COEG-3");

    // Prototype: kopya iki dedektörü de kendi kopyalarıyla taşır
    device->setId(1);
    device->setInactive();
    Device* copy = device->clone();
    SmokeGasDetector* copyDetector = dynamic_cast<SmokeGasDetector*>(copy);
    CHECK(copyDetector != NULL);
    if (copyDetector != NULL) {
        CHECK(copy->getId() == 0 && copy->isOn() && copy->isActive());
        CHECK(copy->getInfo() == "Hall (Smoke + Gas)");
        CHECK(copy->getName() == device->getName());
        CHECK(&copyDetector->getSmokeDetector() != &detector->getSmokeDetector());
        CHECK(copyDetector->getGasDetector().getInfo() == "Hall (Gas)");
    }
    delete copy;
    CHECK(detector->getSmokeDetector().getInfo() == "Hall (Smoke)");   // orijinal sağlam
    delete device;
}

// Adım 25: tetikleyici dedektörün kendisinde, olay core'daki tek cihazdan gelir
static void testDetectionSensor() {
    std::cout << "[devices] Duman/gaz algilama" << std::endl;
    Device* device = DetectorSystemFactory().create();
    SmokeGasDetector* detector = dynamic_cast<SmokeGasDetector*>(device);
    CHECK(detector != NULL);
    if (detector == NULL) {
        delete device;
        return;
    }
    RecordingListener listener;
    detector->addSensorListener(&listener);

    CHECK(detector->detectSmoke());
    CHECK(listener.count == 1);
    CHECK(listener.last == device);                // ui SmartHome'daki cihazı görür
    CHECK(listener.event == SENSOR_SMOKE);
    CHECK(detector->isTriggered() && detector->getSmokeDetector().isTriggered());
    CHECK(!detector->getGasDetector().isTriggered());

    CHECK(detector->detectGas());
    CHECK(listener.count == 2 && listener.event == SENSOR_GAS);

    detector->resetTrigger();                      // kullanıcı onayladı
    CHECK(!detector->isTriggered());
    CHECK(!detector->getSmokeDetector().isTriggered() && !detector->getGasDetector().isTriggered());

    // Kopya: listener'sız başlar ama kendi parçalarını dinler
    Device* copy = device->clone();
    SmokeGasDetector* copyDetector = dynamic_cast<SmokeGasDetector*>(copy);
    CHECK(copyDetector != NULL);
    if (copyDetector != NULL) {
        RecordingListener copyListener;
        copyDetector->addSensorListener(&copyListener);
        CHECK(copyDetector->detectGas());
        CHECK(copyListener.count == 1 && copyListener.last == copy);
        CHECK(listener.count == 2);                // orijinalin listener'ı haber almaz
        copyDetector->removeSensorListener(&copyListener);
    }
    delete copy;

    device->setInactive();                         // bozuk dedektör algılamaz
    CHECK(!detector->detectSmoke() && listener.count == 2);
    delete device;
}

static void testAlarm() {
    std::cout << "[devices] Alarm" << std::endl;
    Alarm& alarm = Alarm::getInstance();
    CHECK(&alarm == &Alarm::getInstance());      // Singleton
    CHECK(!alarm.isRinging());
    CHECK(alarm.getInfo() == "Alarm: armed");
    CHECK(alarm.getName() == "Bosch AMAX 2100");
    alarm.deactivate();                          // çalmıyorken etkisiz
    CHECK(!alarm.isRinging());
    alarm.activate();
    alarm.activate();                            // ikinci çağrı durumu değiştirmez
    CHECK(alarm.isRinging());
    CHECK(alarm.getInfo() == "Alarm: ringing");
    alarm.deactivate();                          // adım 25: kullanıcı onayladı
    CHECK(!alarm.isRinging());
    CHECK(alarm.getInfo() == "Alarm: armed");

    // Mesajlar: her durum değişikliğinde bir kez yazılır
    std::ostringstream out;
    alarm.setOutput(out);
    alarm.activate();
    alarm.activate();
    CHECK(out.str() == "ALARM! The alarm is ringing.\n");
    out.str("");
    alarm.deactivate();
    alarm.deactivate();
    CHECK(out.str() == "The alarm is acknowledged and stopped.\n");
    alarm.setOutput(std::cout);                  // singleton, sonraki kodu etkilemesin
}

static void testChinaLight() {
    std::cout << "[devices] ChinaLightAdapter" << std::endl;
    ChinaLightFactory factory;
    Device* device = factory.create();
    CHECK(device != NULL);
    CHECK(device->getType() == DEV_LIGHT);       // sistem normal ışık gibi görür (Light 11)
    ChinaLightAdapter* adapter = dynamic_cast<ChinaLightAdapter*>(device);
    CHECK(adapter != NULL);
    if (adapter == NULL) {
        delete device;
        return;
    }
    CHECK(adapter->getInfo() == "Chandelier, White, 80%, China connector");
    CHECK(adapter->getName() == "Opple LED A60");        // marka-model adaptee'den gelir
    CHECK(adapter->getConnector().getLevel() == 204);   // 80% -> 0-255 seviyesi

    CHECK(adapter->powerOn() && adapter->getConnector().isSwitchedOn());   // adım 31
    configureWith(*adapter, "Lamp\nRed\n50\n");
    CHECK(adapter->getConnector().getLevel() == 128);
    CHECK(adapter->getInfo() == "Lamp, Red, 50%, China connector");

    Device* copy = adapter->clone();
    ChinaLightAdapter* copyAdapter = dynamic_cast<ChinaLightAdapter*>(copy);
    CHECK(copyAdapter != NULL);
    if (copyAdapter != NULL) {
        CHECK(copy->getId() == 0 && !copy->isOn());
        CHECK(!copyAdapter->getConnector().isSwitchedOn());
        CHECK(adapter->isOn() && adapter->getConnector().isSwitchedOn());
    }
    CHECK(adapter->powerOff() && !adapter->getConnector().isSwitchedOn());
    delete copy;
    delete device;
}

static void testFailureNotification() {
    std::cout << "[devices] Ariza bildirimi" << std::endl;
    PhilipsLight light("Chandelier", "White", 80);
    CountingObserver observer;
    light.attach(&observer);
    light.attach(&observer);                     // aynı observer iki kez eklenmez
    light.setInactive();                         // adım 27
    CHECK(observer.count == 1);
    light.setInactive();                         // zaten bozuk, tekrar bildirmez
    CHECK(observer.count == 1);
    light.setActive();
    CHECK(light.isActive());
    light.detach(&observer);
    light.setInactive();
    CHECK(observer.count == 1);                  // ayrılan observer haber almaz
}

static void testFactories() {
    std::cout << "[devices] Factory'ler NULL donmez" << std::endl;
    LightFactory light;
    OsramLightFactory osram;
    ChinaLightFactory china;
    CameraFactory camera;
    XiaomiCameraFactory xiaomi;
    SamsungTVFactory samsung;
    LGTVFactory lg;
    SoundSystemFactory sound;
    DetectorSystemFactory detector;
    const DeviceFactory* factories[] = { &light, &osram, &china, &camera, &xiaomi, &samsung, &lg, &sound, &detector };
    const int count = sizeof(factories) / sizeof(factories[0]);
    for (int i = 0; i < count; ++i) {
        Device* device = factories[i]->create();
        CHECK(device != NULL);
        if (device == NULL) {
            continue;
        }
        // Her tür için: bozuk cihazın kopyası sağlam başlar
        device->setInactive();
        Device* copy = device->clone();
        CHECK(copy != NULL && copy->isActive());
        delete copy;
        delete device;
    }
}

int main() {
    testLight();
    testLightBrands();
    testCamera();
    testCameraBrands();
    testMotionSensor();
    testTV();
    testSoundSystem();
    testDetectors();
    testSmokeGasDetector();
    testDetectionSensor();
    testAlarm();
    testChinaLight();
    testFailureNotification();
    testFactories();
    std::cout << (g_checks - g_failures) << "/" << g_checks << " kontrol gecti" << std::endl;
    return g_failures == 0 ? 0 : 1;
}
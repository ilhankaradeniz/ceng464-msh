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

// Soru metinlerini testte göstermemek için çıktıyı yutar
static void configureWith(Device& device, const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    device.configure(in, out);
}

static void testLight() {
    std::cout << "[devices] Light" << std::endl;
    Light light("Chandelier", "White", 80);
    CHECK(light.getType() == DEV_LIGHT);
    CHECK(light.getInfo() == "Chandelier, White, 80%");
    CHECK(!light.isOn());

    // Prototype (REQ10): Light 1 -> Light 2..10
    light.setId(1);
    light.powerOn();
    Device* copy = light.clone();
    CHECK(copy != NULL);
    CHECK(copy->getInfo() == light.getInfo());
    CHECK(copy->getId() == 0);
    CHECK(!copy->isOn());
    CHECK(light.isOn() && light.getId() == 1);   // orijinal etkilenmez
    delete copy;

    // configure: boş satır varsayılanı korur, geçersiz değer tekrar sorulur
    configureWith(light, "Lamp\n\n150\nabc\n55\n");
    CHECK(light.getInfo() == "Lamp, White, 55%");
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

static void testTV() {
    std::cout << "[devices] TV" << std::endl;
    SamsungTVFactory samsungFactory;
    LGTVFactory lgFactory;
    Device* samsung = samsungFactory.create();
    Device* lg = lgFactory.create();
    CHECK(samsung != NULL && lg != NULL);
    CHECK(samsung->getType() == DEV_TV && lg->getType() == DEV_TV);
    CHECK(samsung->getName() == "Samsung");
    CHECK(lg->getName() == "LG");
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
    CHECK(sound->getName() == "Music System");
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

    // REQ6: kritik, açık başlar, kapatılamaz
    CHECK(smoke->isCritical() && gas->isCritical());
    CHECK(smoke->isOn() && gas->isOn());
    CHECK(!smoke->powerOff() && smoke->isOn());
    CHECK(!gas->powerOff() && gas->isOn());

    configureWith(*smoke, "Kitchen\n");
    CHECK(smoke->getInfo() == "Kitchen (Smoke)");
    configureWith(*gas, "\n");
    CHECK(gas->getName() == "S&G Detector");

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

    // Adım 10: ad bir kez sorulur, iki dedektör aynı adı alır
    std::istringstream in("Hall\n");
    std::ostringstream out;
    configureDetectorFamily(*smoke, *gas, in, out);
    CHECK(smoke->getInfo() == "Hall (Smoke)");
    CHECK(gas->getInfo() == "Hall (Gas)");
    CHECK(out.str().find("Detector name") == out.str().rfind("Detector name"));   // tek soru
    delete smoke;
    delete gas;
}

static void testAlarm() {
    std::cout << "[devices] Alarm" << std::endl;
    Alarm& alarm = Alarm::getInstance();
    CHECK(&alarm == &Alarm::getInstance());      // Singleton
    CHECK(!alarm.isRinging());
    CHECK(alarm.getInfo() == "Alarm: armed");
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
    Light light("Chandelier", "White", 80);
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
    ChinaLightFactory china;
    CameraFactory camera;
    SamsungTVFactory samsung;
    LGTVFactory lg;
    SoundSystemFactory sound;
    const DeviceFactory* factories[] = { &light, &china, &camera, &samsung, &lg, &sound };
    for (int i = 0; i < 6; ++i) {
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
    testCamera();
    testTV();
    testSoundSystem();
    testDetectors();
    testAlarm();
    testChinaLight();
    testFailureNotification();
    testFactories();
    std::cout << (g_checks - g_failures) << "/" << g_checks << " kontrol gecti" << std::endl;
    return g_failures == 0 ? 0 : 1;
}
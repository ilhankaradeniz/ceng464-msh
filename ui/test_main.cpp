// ui modülünün testleri (Developer 3).
// Hata varsa program 1 döndürür, böylece CI testi kırmızıya çevirir.
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Camera.h"
#include "DetectionFlow.h"
#include "Detector.h"
#include "DeviceFactory.h"
#include "EmergencyDispatcher.h"
#include "SmartHome.h"
#include "Device.h"
#include "SecurityFlow.h"
#include "Timer.h"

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

// Test ışığı: devices modülündeki Light'a bağlı kalmadan Device davranışını kullanır.
class TestLight : public Device {
public:
    explicit TestLight(const std::string& name) : Device(DEV_LIGHT, name) {}
    virtual Device* clone() const { return new TestLight(name_); }
    virtual std::string getInfo() const { return name_; }
};

static int countOn(const std::vector<Device*>& lights) {
    int on = 0;
    for (std::vector<Device*>::size_type i = 0; i < lights.size(); ++i) {
        if (lights[i]->isOn()) {
            ++on;
        }
    }
    return on;
}

// Beklemeden çalışan sahte Timer. Her beklemeyi ve o anda açık ışık sayısını kaydeder.
// pressKeyAt: kaçıncı waitForKey çağrısında (1'den başlar) kullanıcı Enter'a basar; 0 = hiç.
class FakeTimer : public Timer {
public:
    FakeTimer(const std::vector<Device*>& lights, int pressKeyAt)
        : lights_(lights), pressKeyAt_(pressKeyAt), keyWaitCount_(0) {}

    virtual void wait(int seconds) {
        record(seconds, false);
    }

    virtual bool waitForKey(int seconds) {
        record(seconds, true);
        ++keyWaitCount_;
        return keyWaitCount_ == pressKeyAt_;
    }

    std::vector<int> seconds;       // her beklemenin süresi
    std::vector<bool> interruptible; // bekleme waitForKey ile mi yapıldı
    std::vector<int> lightsOn;      // bekleme anında açık ışık sayısı

private:
    void record(int s, bool key) {
        seconds.push_back(s);
        interruptible.push_back(key);
        lightsOn.push_back(countOn(lights_));
    }

    const std::vector<Device*>& lights_;
    int pressKeyAt_;
    int keyWaitCount_;
};

static bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

// Üç ışık: Light 1 açık, Light 2 kapalı, Light 3 bozuk (INACTIVE) ve kapalı.
struct House {
    House() : l1("Light 1"), l2("Light 2"), l3("Light 3") {
        l1.powerOn();
        l3.setInactive();
        lights.push_back(&l1);
        lights.push_back(&l2);
        lights.push_back(&l3);
    }
    TestLight l1, l2, l3;
    std::vector<Device*> lights;
};

static void testSecuritySequence() {
    std::cout << "[ui] Guvenlik akisi: alarm 5 sn -> isiklar 5 sn -> polis (adim 26)" << std::endl;
    House house;
    FakeTimer timer(house.lights, 0);
    std::ostringstream out;
    SecurityFlow flow(timer, out);

    bool stopped = flow.run("Motion detected by Camera 1.", house.lights);

    CHECK(!stopped);
    CHECK(timer.seconds.size() == 2);
    CHECK(timer.seconds[0] == 5 && !timer.interruptible[0]);   // alarm, kesilemez
    CHECK(timer.seconds[1] == 5 && !timer.interruptible[1]);   // ışıklar, kesilemez
    CHECK(timer.lightsOn[0] == 1);   // alarm çalarken ışıklar değişmez
    CHECK(timer.lightsOn[1] == 2);   // bütün ışıklar yanar, bozuk Light 3 hariç
    CHECK(contains(out.str(), "Motion detected by Camera 1."));
    CHECK(contains(out.str(), "A call is placed to Police."));
}

static void testSecurityRestoresLights() {
    std::cout << "[ui] Guvenlik akisi sonunda isiklar eski haline doner" << std::endl;
    House house;
    FakeTimer timer(house.lights, 0);
    std::ostringstream out;
    SecurityFlow flow(timer, out);
    flow.run("Motion detected.", house.lights);

    CHECK(house.l1.isOn());
    CHECK(!house.l2.isOn());
    CHECK(!house.l3.isOn());
}

static void testDetectionAcknowledgedDuringAlarm() {
    std::cout << "[ui] Algilama: alarm 10 sn icinde onaylanir (adim 25)" << std::endl;
    House house;
    FakeTimer timer(house.lights, 1);
    std::ostringstream out;
    DetectionFlow flow(timer, out);

    bool stopped = flow.run("Smoke detected.", house.lights);

    CHECK(stopped);
    CHECK(timer.seconds.size() == 1);
    CHECK(timer.seconds[0] == 10 && timer.interruptible[0]);
    CHECK(!contains(out.str(), "Lights ON"));
    CHECK(!contains(out.str(), "Fire Station"));
    CHECK(contains(out.str(), "stopped by the user"));
    CHECK(house.l1.isOn() && !house.l2.isOn());
}

static void testDetectionAcknowledgedWhileBlinking() {
    std::cout << "[ui] Algilama: isiklar yanip sonerken onaylanir (REQ15)" << std::endl;
    House house;
    FakeTimer timer(house.lights, 4);   // alarm + 3. yanıp sönme
    std::ostringstream out;
    DetectionFlow flow(timer, out);

    bool stopped = flow.run("Gas detected.", house.lights);

    CHECK(stopped);
    CHECK(timer.seconds.size() == 4);
    CHECK(timer.seconds[1] == 1 && timer.seconds[2] == 1 && timer.seconds[3] == 1);
    CHECK(timer.lightsOn[1] == 2);   // açık (bozuk Light 3 yanmaz)
    CHECK(timer.lightsOn[2] == 0);   // kapalı
    CHECK(timer.lightsOn[3] == 2);   // açık
    CHECK(!contains(out.str(), "Fire Station"));
    CHECK(house.l1.isOn() && !house.l2.isOn() && !house.l3.isOn());
}

static void testDetectionCallsFireStation() {
    std::cout << "[ui] Algilama: onay yoksa itfaiye aranir (REQ16)" << std::endl;
    House house;
    FakeTimer timer(house.lights, 0);
    std::ostringstream out;
    DetectionFlow flow(timer, out, 10, 6);

    bool stopped = flow.run("Smoke detected.", house.lights);

    CHECK(!stopped);
    CHECK(timer.seconds.size() == 7);   // alarm + 6 yanıp sönme
    bool allInterruptible = true;
    for (std::vector<bool>::size_type i = 0; i < timer.interruptible.size(); ++i) {
        allInterruptible = allInterruptible && timer.interruptible[i];
    }
    CHECK(allInterruptible);
    CHECK(contains(out.str(), "A call is placed to Fire Station."));
    CHECK(!contains(out.str(), "stopped by the user"));
    CHECK(house.l1.isOn() && !house.l2.isOn());
}

static void testNoLights() {
    std::cout << "[ui] Evde isik yokken akislar calisir" << std::endl;
    std::vector<Device*> none;
    FakeTimer timer(none, 0);
    std::ostringstream out;
    SecurityFlow security(timer, out);
    DetectionFlow detection(timer, out);
    CHECK(!security.run("Motion detected.", none));
    CHECK(!detection.run("Smoke detected.", none));
    CHECK(contains(out.str(), "Police") && contains(out.str(), "Fire Station"));
}

// ---- EmergencyDispatcher (integrator): gerçek SmartHome ve gerçek cihazlarla ----

// Ev: 2 ışık, 1 kamera, 1 duman-gaz dedektörü. Normal modda ışıklar açık başlar.
struct SensorHouse {
    SensorHouse() {
        home.addDevice(LightFactory().create());
        home.addDevice(LightFactory().create());
        camera = dynamic_cast<Camera*>(CameraFactory().create());
        detector = dynamic_cast<SmokeGasDetector*>(DetectorSystemFactory().create());
        home.addDevice(camera);
        home.addDevice(detector);
        lights = home.getDevices(DEV_LIGHT);
    }
    SmartHome home;
    Camera* camera;                 // sahibi home
    SmokeGasDetector* detector;     // sahibi home
    std::vector<Device*> lights;
};

static void testDispatcherMotion() {
    std::cout << "[ui] Kopru: kamera hareket algilar -> guvenlik akisi (adim 26)" << std::endl;
    SensorHouse house;
    FakeTimer timer(house.lights, 0);
    std::ostringstream out;
    EmergencyDispatcher dispatcher(house.home, timer, out);
    dispatcher.watch(*house.camera);

    CHECK(house.camera->detectMotion());
    CHECK(contains(out.str(), "Motion detected by Camera 1."));
    CHECK(contains(out.str(), "A call is placed to Police."));
    CHECK(timer.seconds.size() == 2);
    CHECK(!house.camera->isTriggered());   // akış bitince sensör sıfırlanır
}

static void testDispatcherSmoke() {
    std::cout << "[ui] Kopru: duman algilanir, kullanici onaylar (adim 25)" << std::endl;
    SensorHouse house;
    FakeTimer timer(house.lights, 1);   // ilk beklemede Enter
    std::ostringstream out;
    EmergencyDispatcher dispatcher(house.home, timer, out);
    dispatcher.watch(*house.detector);

    CHECK(house.detector->detectSmoke());
    CHECK(contains(out.str(), "Smoke detected by Smoke and Gas Detector 1."));
    CHECK(contains(out.str(), "stopped by the user"));
    CHECK(!contains(out.str(), "Fire Station"));
}

static void testDispatcherIgnoresUnwatched() {
    std::cout << "[ui] Kopru: dinlenmeyen ya da kapali kamera akis baslatmaz" << std::endl;
    SensorHouse house;
    FakeTimer timer(house.lights, 0);
    std::ostringstream out;
    EmergencyDispatcher dispatcher(house.home, timer, out);

    house.camera->detectMotion();          // watch() çağrılmadı
    CHECK(out.str().empty());

    dispatcher.watch(*house.camera);
    house.camera->powerOff();
    CHECK(!house.camera->detectMotion());  // kapalı kamera algılamaz (DEV-22)
    CHECK(out.str().empty());
}

static void testDispatcherUnwatchesOnDestroy() {
    std::cout << "[ui] Kopru: yok edilince sensorlerden ayrilir (sarkan isaretci yok)" << std::endl;
    SensorHouse house;
    FakeTimer timer(house.lights, 0);
    std::ostringstream out;
    {
        EmergencyDispatcher dispatcher(house.home, timer, out);
        dispatcher.watch(*house.camera);
    }   // dispatcher burada yok edilir, kamera hâlâ yaşıyor
    CHECK(house.camera->detectMotion());   // silinmiş listener çağrılsaydı tanımsız davranış olurdu
    CHECK(out.str().empty());
}

int main() {
    testSecuritySequence();
    testSecurityRestoresLights();
    testDetectionAcknowledgedDuringAlarm();
    testDetectionAcknowledgedWhileBlinking();
    testDetectionCallsFireStation();
    testNoLights();
    testDispatcherMotion();
    testDispatcherSmoke();
    testDispatcherIgnoresUnwatched();
    testDispatcherUnwatchesOnDestroy();
    std::cout << (g_checks - g_failures) << "/" << g_checks << " kontrol gecti" << std::endl;
    return g_failures == 0 ? 0 : 1;
}

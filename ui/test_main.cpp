// ui modülünün testleri (Developer 3).
// Hata varsa program 1 döndürür, böylece CI testi kırmızıya çevirir.
#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Alarm.h"
#include "Camera.h"
#include "DetectionFlow.h"
#include "Detector.h"
#include "DeviceFactory.h"
#include "EmergencyDispatcher.h"
#include "Logger.h"
#include "MenuInvoker.h"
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

// ---- Menu (Command pattern): MenuInvoker yazılı girişle, gerçek SmartHome ile ----

// Menüyü verilen girişle çalıştırır ve ekran çıktısını döndürür.
// pressKeyAt: FakeTimer'daki gibi, kaçıncı waitForKey'de Enter'a basılır (0 = hiç).
static std::string runMenu(SmartHome& home, const std::string& input, int pressKeyAt) {
    std::vector<Device*> none;
    FakeTimer timer(none, pressKeyAt);
    std::istringstream in(input);
    std::ostringstream out;
    std::ostringstream alarmOut;                 // alarm mesajları test çıktısını kirletmesin
    Alarm::getInstance().setOutput(alarmOut);
    {
        MenuInvoker menu(home, in, out, timer);
        menu.run();
    }
    Alarm::getInstance().setOutput(std::cout);
    return out.str();
}

static int countOf(const std::string& text, const std::string& part) {
    int count = 0;
    for (std::string::size_type at = text.find(part); at != std::string::npos;
         at = text.find(part, at + part.size())) {
        ++count;
    }
    return count;
}

static void testMenuItemsAndInvalidKey() {
    std::cout << "[ui] Menu: [1]..[10] gosterilir, gecersiz tus hata verir (UI-01, 02, 07)" << std::endl;
    SmartHome home;
    std::string out = runMenu(home, "99\nabc\n10\n", 0);

    CHECK(contains(out, "[1] Get Home Status"));
    CHECK(contains(out, "[2] Add Device"));
    CHECK(contains(out, "[7] Change State"));
    CHECK(contains(out, "[10] Shutdown"));
    CHECK(countOf(out, "Invalid choice.") == 2);
    CHECK(countOf(out, "[10] Shutdown") == 3);    // her işlemden sonra menü tekrar
    CHECK(contains(out, "MSH is shutting down."));
}

static void testMenuStopsAtEndOfInput() {
    std::cout << "[ui] Menu: giris biterse dongu kapanir" << std::endl;
    SmartHome home;
    std::string out = runMenu(home, "1\n", 0);
    CHECK(contains(out, "Mode: Normal, State: Normal"));
    CHECK(contains(out, "Input ended. MSH is shutting down."));
}

static void testMenuAddCopiesConfiguration() {
    std::cout << "[ui] Menu: 3 isik eklenir, ilk isigin ayari kopyalanir (UI-04, UI-23)" << std::endl;
    SmartHome home;
    // tür, adet, konnektör, ad, renk, parlaklık, kopyala
    std::string out = runMenu(home, "2\nL\n3\n\nLamp\nRed\n40\ny\n10\n", 0);

    std::vector<Device*> lights = home.getDevices(DEV_LIGHT);
    CHECK(lights.size() == 3);
    CHECK(contains(out, "Light 1..3 added."));
    bool allCopied = lights.size() == 3;
    for (std::vector<Device*>::size_type i = 0; i < lights.size(); ++i) {
        allCopied = allCopied && lights[i]->getInfo() == "Lamp, Red, 40%";
    }
    CHECK(allCopied);
}

static void testMenuAddWithoutCopy() {
    std::cout << "[ui] Menu: kopyalanmazsa her kamera ayri ayarlanir" << std::endl;
    SmartHome home;
    // kamera 1: varsayılan ayarlar, kopyalama yok, kamera 2: off, 30 fps, no
    std::string out = runMenu(home, "2\nC\n2\n\n\n\nn\noff\n30\nno\n10\n", 0);

    std::vector<Device*> cameras = home.getDevices(DEV_CAMERA);
    CHECK(cameras.size() == 2);
    CHECK(contains(out, "Camera 1..2 added."));
    CHECK(cameras.size() == 2 && contains(cameras[0]->getInfo(), "Motion detection: ON, FPS: 24"));
    CHECK(cameras.size() == 2 && cameras[1]->getInfo() ==
          "Motion detection: OFF, FPS: 30, Night vision: No");
}

static void testMenuAddTvAndChinaLight() {
    std::cout << "[ui] Menu: TV markasi sorulur, Cin isigi Adapter ile eklenir (UI-14, adim 30)" << std::endl;
    SmartHome home;
    std::string out = runMenu(home, "2\nT\n1\nL\n2\nL\n1\nC\n\n\n\n10\n", 0);

    CHECK(contains(out, "LG TV added (TV 1)."));
    CHECK(contains(out, "Light 1 added."));
    std::vector<Device*> lights = home.getDevices(DEV_LIGHT);
    CHECK(lights.size() == 1 && contains(lights[0]->getInfo(), "China connector"));
}

static void testMenuRemoveAndPower() {
    std::cout << "[ui] Menu: silme, acma, kapatma mesajlari (UI-12, UI-13, REQ6)" << std::endl;
    SmartHome home;
    std::string out = runMenu(home,
        "2\nL\n2\n\n\n\n\ny\n"      // Light 1..2
        "2\nD\n1\n\n"               // Smoke and Gas Detector 1
        "3\nL\n2\n"                 // Light 2 removed
        "3\nL\n2\n"                 // Light 2 not found
        "5\nL\n1\n"                 // Light 1 kapanır
        "5\nD\n1\n"                 // dedektör kapatılamaz
        "4\nL\n7\n"                 // olmayan ışık
        "3\nT\n"                    // hiç TV yok
        "10\n", 0);

    CHECK(contains(out, "Light 2 removed."));
    CHECK(contains(out, "Light 2 not found."));
    CHECK(contains(out, "Light 1 is powered off."));
    CHECK(contains(out, "Smoke and Gas Detector 1 cannot be powered off."));
    CHECK(contains(out, "Light 7 not found."));
    CHECK(contains(out, "There is no TV in the home."));
    CHECK(home.getDevices(DEV_LIGHT).size() == 1);
    CHECK(home.getDevices(DEV_DETECTOR).size() == 1 && home.getDevices(DEV_DETECTOR)[0]->isOn());
}

static void testMenuModeAndState() {
    std::cout << "[ui] Menu: mode ve state degisimi, onceki/sonraki (UI-09, UI-15, REQ12)" << std::endl;
    SmartHome home;
    std::string out = runMenu(home, "6\nP\n7\nS\n7\nH\n7\nP\n7\nX\n7\nX\n6\nZ\n10\n", 0);

    CHECK(contains(out, "Mode changed to Party"));
    CHECK(contains(out, "State changed to Sleep"));
    CHECK(contains(out, "State changed to High Performance"));
    CHECK(contains(out, "There is no next state."));
    CHECK(countOf(out, "Invalid choice.") == 1);  // olmayan mode harfi
    CHECK(home.getModeName() == "Party");
    CHECK(home.getStateName() == "High Performance");
}

static void testMenuSimulateEvents() {
    std::cout << "[ui] Menu: olay simulasyonu sensor uzerinden akisi baslatir (UI-16)" << std::endl;
    SmartHome home;
    std::string out = runMenu(home,
        "2\nC\n1\n\n\n\n"           // Camera 1
        "2\nD\n1\n\n"               // Smoke and Gas Detector 1
        "2\nL\n1\n\n\n\n\n"         // Light 1
        "0\nM\n1\n"                 // hareket: güvenlik akışı
        "0\nG\n1\n"                 // gaz: algılama akışı, ilk beklemede Enter
        "0\nF\nL\n1\nS\n"           // Light 1 bozulur, SMS
        "0\nF\nL\n1\n"              // zaten bozuk
        "4\nL\n1\n"                 // bozuk ışık açılmaz
        "10\n", 1);

    CHECK(contains(out, "Motion detected by Camera 1."));
    CHECK(contains(out, "A call is placed to Police."));
    CHECK(contains(out, "Gas detected by Smoke and Gas Detector 1."));
    CHECK(contains(out, "Detection sequence stopped by the user."));
    CHECK(!contains(out, "Fire Station"));
    CHECK(contains(out, "Light 1 is now INACTIVE."));
    CHECK(contains(out, "Light 1 is already INACTIVE."));
    CHECK(contains(out, "Light 1 is INACTIVE and cannot be powered on."));
}

static void testMenuWritesOneLogLinePerOperation() {
    std::cout << "[ui] Menu: her islem log'a bir satir yazar (LLR-COM-02)" << std::endl;
    const char* fileName = "ui_test.log";
    Logger& logger = Logger::getInstance();
    CHECK(logger.open(fileName));
    {
        SmartHome home;
        runMenu(home, "1\n6\nE\n9\n10\n", 0);
    }
    logger.close();

    std::ifstream in(fileName);
    std::vector<std::string> lines;
    for (std::string line; std::getline(in, line);) {
        lines.push_back(line);
    }
    in.close();
    std::remove(fileName);

    CHECK(lines.size() == 4);
    CHECK(lines.size() == 4 && contains(lines[0], "Menu 1: Get Home Status"));
    CHECK(lines.size() == 4 && contains(lines[1], "Menu 6: Mode changed to Evening"));
    CHECK(lines.size() == 4 && contains(lines[2], "Menu 9: About"));
    CHECK(lines.size() == 4 && contains(lines[3], "Menu 10: Shutdown"));
}

// Senaryonun 31 adımı menüden, baştan sona. Adım 25'te kullanıcı alarmı onaylar
// (FakeTimer'ın ilk waitForKey'i), adım 26'da güvenlik akışı sonuna kadar gider.
static void testMenuScenario() {
    std::cout << "[ui] Menu: senaryonun 31 adimi bastan sona" << std::endl;
    const char* steps[] = {
        "9", "8", "1",                                   // 2-4: About, Manual, Status
        "2", "L", "10", "", "", "", "", "y",             // 5-6: 10 ışık, ayar kopyalanır
        "2", "C", "4", "", "", "", "y",                  // 7-8: 4 kamera, ayar kopyalanır
        "2", "T", "1", "S",                              // 9: Samsung TV
        "2", "D", "1", "",                               // 10: duman-gaz dedektörü
        "2", "T", "1", "S",                              // 11: ikinci TV
        "1",                                             // 12
        "3", "T", "1",                                   // 13: TV 1 silinir
        "2", "T", "1", "L",                              // 14: LG TV
        "3", "L", "6",                                   // 15: Light 6 silinir
        "1", "6", "P", "1", "6", "E", "1",               // 16-20: Party, Evening
        "7", "S", "7", "H", "7", "P", "1",               // 21-24: Sleep, High Perf., Previous
        "0", "S", "1",                                   // 25: duman, onaylanır
        "0", "M", "1",                                   // 26: hareket, polis
        "0", "F", "L", "2", "S",                         // 27: Light 2 bozulur, SMS
        "5", "L", "2",                                   // 28: Light 2 kapatılır
        "3", "L", "2",                                   // 29: Light 2 silinir
        "2", "L", "1", "C", "", "", "",                  // 30: Çin ışığı -> Light 11
        "4", "L", "11",                                  // 31: Light 11 açılır
        "1", "10"
    };
    std::string input;
    for (std::size_t i = 0; i < sizeof(steps) / sizeof(steps[0]); ++i) {
        input += std::string(steps[i]) + "\n";
    }

    SmartHome home;
    std::string out = runMenu(home, input, 1);

    CHECK(contains(out, "Light 1..10 added."));
    CHECK(contains(out, "Camera 1..4 added."));
    CHECK(contains(out, "Samsung TV added (TV 1)."));
    CHECK(contains(out, "Smoke and Gas Detector 1 added."));
    CHECK(contains(out, "TV 1 removed."));
    CHECK(contains(out, "LG TV added (TV 3)."));
    CHECK(contains(out, "Light 6 removed."));
    CHECK(contains(out, "Mode changed to Party"));
    CHECK(contains(out, "Mode: Evening, State: Sleep"));
    CHECK(contains(out, "Detection sequence stopped by the user."));
    CHECK(contains(out, "A call is placed to Police."));
    CHECK(contains(out, "Light 2: off INACTIVE"));
    CHECK(contains(out, "Light 2 removed."));
    CHECK(contains(out, "Light 11 added."));
    CHECK(contains(out, "Light 11 is powered on."));
    CHECK(!contains(out, "Invalid"));
    CHECK(contains(out, "MSH is shutting down."));

    std::vector<Device*> lights = home.getDevices(DEV_LIGHT);
    CHECK(lights.size() == 9);                      // 10 - Light 6 - Light 2 + Light 11
    CHECK(!lights.empty() && lights.back()->getId() == 11 && lights.back()->isOn());
    CHECK(home.getDevices(DEV_TV).size() == 2);
    CHECK(home.getDevices(DEV_CAMERA).size() == 4);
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
    testMenuItemsAndInvalidKey();
    testMenuStopsAtEndOfInput();
    testMenuAddCopiesConfiguration();
    testMenuAddWithoutCopy();
    testMenuAddTvAndChinaLight();
    testMenuRemoveAndPower();
    testMenuModeAndState();
    testMenuSimulateEvents();
    testMenuWritesOneLogLinePerOperation();
    testMenuScenario();
    std::cout << (g_checks - g_failures) << "/" << g_checks << " kontrol gecti" << std::endl;
    return g_failures == 0 ? 0 : 1;
}

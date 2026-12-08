#include <iostream>
#include <string>
#include "TestFramework.h"
#include "FakeDevices.h"
#include "SmartHome.h"

using namespace std;

// Metin içinde aranan parça var mı?
static bool contains(const string& text, const string& part) {
    return text.find(part) != string::npos;
}

// Dev 1'in SoundSystemFactory'si henüz NULL dönüyor. Gerçek ses sistemi
// gelene kadar testlerde sahtesini ekliyoruz.
static void ensureSoundSystem(SmartHome& home) {
    if (home.getDevices(DEV_SOUND).empty()) {
        home.addDevice(new FakeDevice(DEV_SOUND, "Music System"));
    }
}

static void testStartsInNormal() {
    cout << "testStartsInNormal" << endl;
    SmartHome home;
    ensureSoundSystem(home);
    CHECK(home.getModeName() == "Normal");
    CHECK(home.getStateName() == "Normal");

    string status = home.getHomeStatus();                     // adım 4
    CHECK(contains(status, "Mode: Normal, State: Normal"));
    CHECK(contains(status, "Music System off"));
}

static void testAddDeviceAppliesMode() {
    cout << "testAddDeviceAppliesMode" << endl;
    SmartHome home;
    home.setMode(MODE_CINEMA);
    Device* light = new FakeDevice(DEV_LIGHT, "Chandelier");
    Device* tv = new FakeDevice(DEV_TV, "Samsung");
    home.addDevice(light);
    home.addDevice(tv);
    CHECK(!light->isOn());          // Cinema: ışık kapalı
    CHECK(tv->isOn());              // Cinema: TV açık
    CHECK(home.addDevice(NULL) == 0);
}

static void testPowerResults() {
    cout << "testPowerResults" << endl;
    SmartHome home;
    home.addDevice(new FakeDevice(DEV_LIGHT, "Chandelier"));
    home.addDevice(new FakeDetector());

    CHECK(home.powerOn(DEV_LIGHT, 99) == POWER_NOT_FOUND);
    CHECK(home.powerOff(DEV_DETECTOR, 1) == POWER_CRITICAL);
    CHECK(home.powerOff(DEV_LIGHT, 1) == POWER_OK);

    home.simulateFailure(DEV_LIGHT, 1);
    CHECK(home.powerOn(DEV_LIGHT, 1) == POWER_INACTIVE);
    CHECK(!home.simulateFailure(DEV_TV, 1));                  // böyle bir TV yok
}

static void testNextState() {
    cout << "testNextState" << endl;
    SmartHome home;
    CHECK(!home.previousState());
    home.setState(STATE_LOW_POWER);
    CHECK(home.previousState());
    CHECK(home.getStateName() == "Normal");
    CHECK(home.nextState());
    CHECK(home.getStateName() == "Low Power");
}

// Senaryodaki 31 adımın core tarafı, baştan sona.
static void testScenario() {
    cout << "testScenario" << endl;
    SmartHome home;
    ensureSoundSystem(home);
    home.setNotificationType(NOTIFY_SMS);

    // Adım 5-11: cihazlar eklenir
    int lastLight = 0;
    for (int i = 0; i < 10; ++i) {
        lastLight = home.addDevice(new FakeDevice(DEV_LIGHT, "Chandelier"));
    }
    CHECK(lastLight == 10);
    for (int i = 0; i < 4; ++i) {
        home.addDevice(new FakeDevice(DEV_CAMERA, "Camera"));
    }
    CHECK(home.addDevice(new FakeDevice(DEV_TV, "Samsung")) == 1);
    home.addDevice(new FakeDetector());
    CHECK(home.addDevice(new FakeDevice(DEV_TV, "Samsung")) == 2);

    // Adım 12
    CHECK(contains(home.getHomeStatus(),
        "Light on, Camera on, Smoke and Gas Detector on, TV off, Music System off"));

    // Adım 13-15
    CHECK(home.removeDevice(DEV_TV, 1));
    CHECK(home.addDevice(new FakeDevice(DEV_TV, "LG")) == 3);
    CHECK(home.removeDevice(DEV_LIGHT, 6));
    CHECK(home.getDevices(DEV_LIGHT).size() == 9);

    // Adım 17-18: Party
    home.setMode(MODE_PARTY);
    CHECK(home.getModeName() == "Party");
    CHECK(contains(home.getHomeStatus(),
        "Light on, Camera on, Smoke and Gas Detector on, TV off, Music System on"));

    // Adım 19-20: Evening
    home.setMode(MODE_EVENING);
    CHECK(contains(home.getHomeStatus(),
        "Light off, Camera on, Smoke and Gas Detector on, TV off, Music System off"));

    // Adım 21-24: Sleep → High Performance → Previous
    home.setState(STATE_SLEEP);
    home.setState(STATE_HIGH_PERFORMANCE);
    CHECK(home.previousState());
    CHECK(contains(home.getHomeStatus(), "Mode: Evening, State: Sleep"));

    // Adım 27: Light 2 bozulur, SMS gider, status INACTIVE gösterir
    CHECK(home.simulateFailure(DEV_LIGHT, 2));
    CHECK(contains(home.getHomeStatus(), "Light 2: off INACTIVE"));

    // Adım 28-31
    CHECK(home.powerOff(DEV_LIGHT, 2) == POWER_OK);
    CHECK(home.removeDevice(DEV_LIGHT, 2));
    CHECK(home.addDevice(new FakeDevice(DEV_LIGHT, "China Light")) == 11);
    CHECK(home.powerOn(DEV_LIGHT, 11) == POWER_OK);
}

void runSmartHomeTests() {
    cout << "[SmartHome]" << endl;
    testStartsInNormal();
    testAddDeviceAppliesMode();
    testPowerResults();
    testNextState();
    testScenario();
}
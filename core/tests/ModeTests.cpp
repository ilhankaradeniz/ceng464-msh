#include <iostream>
#include "TestFramework.h"
#include "FakeDevices.h"
#include "Mode.h"

using namespace std;

// Her türden bir cihaz ekler. Hepsi id 1 alır.
static void addOneOfEach(DeviceManager& dm) {
    dm.add(new FakeDevice(DEV_LIGHT, "Light"));
    dm.add(new FakeDevice(DEV_TV, "Samsung"));
    dm.add(new FakeDevice(DEV_SOUND, "Music System"));
    dm.add(new FakeDevice(DEV_CAMERA, "Camera"));
    dm.add(new FakeDetector());
}

// Işık, TV ve müziğin beklenen durumunu kontrol eder.
// Kamera ve dedektör her modda açık olmalı.
static void checkHome(const DeviceManager& dm, bool light, bool tv, bool sound) {
    CHECK(dm.find(DEV_LIGHT, 1)->isOn() == light);
    CHECK(dm.find(DEV_TV, 1)->isOn() == tv);
    CHECK(dm.find(DEV_SOUND, 1)->isOn() == sound);
    CHECK(dm.find(DEV_CAMERA, 1)->isOn());
    CHECK(dm.find(DEV_DETECTOR, 1)->isOn());
}

// Belge 2.5'teki tablo                          ışık   TV     müzik
static void testNormalMode() {
    cout << "testNormalMode" << endl;
    DeviceManager dm;
    addOneOfEach(dm);
    NormalMode mode;
    mode.apply(dm);
    checkHome(dm,                                true,  false, false);
}

static void testEveningMode() {
    cout << "testEveningMode" << endl;
    DeviceManager dm;
    addOneOfEach(dm);
    EveningMode mode;
    mode.apply(dm);
    checkHome(dm,                                false, false, false);
}

static void testPartyMode() {
    cout << "testPartyMode" << endl;
    DeviceManager dm;
    addOneOfEach(dm);
    PartyMode mode;
    mode.apply(dm);
    checkHome(dm,                                true,  false, true);
}

static void testCinemaMode() {
    cout << "testCinemaMode" << endl;
    DeviceManager dm;
    addOneOfEach(dm);
    CinemaMode mode;
    mode.apply(dm);
    checkHome(dm,                                false, true,  false);
}

// Senaryo adım 17-19: Party'den Evening'e geçince müzik ve ışık kapanmalı.
static void testSwitchingModes() {
    cout << "testSwitchingModes" << endl;
    DeviceManager dm;
    addOneOfEach(dm);

    PartyMode party;
    party.apply(dm);
    CHECK(dm.find(DEV_SOUND, 1)->isOn());

    EveningMode evening;
    evening.apply(dm);
    CHECK(!dm.find(DEV_SOUND, 1)->isOn());
    CHECK(!dm.find(DEV_LIGHT, 1)->isOn());
}

// Bozuk cihaz moda rağmen açılmaz.
static void testInactiveDeviceStaysOff() {
    cout << "testInactiveDeviceStaysOff" << endl;
    DeviceManager dm;
    dm.add(new FakeDevice(DEV_LIGHT, "Light"));
    dm.find(DEV_LIGHT, 1)->setInactive();

    NormalMode mode;                      // Normal'de ışık açık olmalı
    mode.apply(dm);
    CHECK(!dm.find(DEV_LIGHT, 1)->isOn());
    CHECK(!dm.find(DEV_LIGHT, 1)->isActive());
}

// Yeni eklenen cihaz o anki modun kuralını almalı (senaryo adım 12).
static void testApplyToNewDevice() {
    cout << "testApplyToNewDevice" << endl;
    DeviceManager dm;
    PartyMode mode;

    Device* light = new FakeDevice(DEV_LIGHT, "Light");
    dm.add(light);
    mode.applyTo(*light);

    Device* tv = new FakeDevice(DEV_TV, "LG");
    dm.add(tv);
    mode.applyTo(*tv);

    CHECK(light->isOn());
    CHECK(!tv->isOn());
}

static void testCreateMode() {
    cout << "testCreateMode" << endl;
    Mode* mode = createMode(MODE_CINEMA);
    CHECK(mode->getType() == MODE_CINEMA);
    CHECK(mode->getName() == "Cinema");
    delete mode;
}

void runModeTests() {
    cout << "[Mode]" << endl;
    testNormalMode();
    testEveningMode();
    testPartyMode();
    testCinemaMode();
    testSwitchingModes();
    testInactiveDeviceStaysOff();
    testApplyToNewDevice();
    testCreateMode();
}
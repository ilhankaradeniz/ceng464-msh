#include <iostream>
#include "TestFramework.h"
#include "FakeDevices.h"
#include "DeviceManager.h"

using namespace std;

static void testIdsArePerType() {
    cout << "testIdsArePerType" << endl;
    DeviceManager dm;
    CHECK(dm.add(new FakeDevice(DEV_LIGHT, "Light")) == 1);
    CHECK(dm.add(new FakeDevice(DEV_LIGHT, "Light")) == 2);
    CHECK(dm.add(new FakeDevice(DEV_TV, "Samsung")) == 1);
    CHECK(dm.add(new FakeDevice(DEV_LIGHT, "Light")) == 3);
    CHECK(dm.getAll().size() == 4);
}

// Senaryo adım 5, 15, 29, 30: 10 ışık, 6 ve 2 silinir, yeni ışık "Light 11" olur.
static void testRemovedIdsAreNotReused() {
    cout << "testRemovedIdsAreNotReused" << endl;
    DeviceManager dm;
    for (int i = 0; i < 10; ++i) {
        dm.add(new FakeDevice(DEV_LIGHT, "Chandelier"));
    }

    CHECK(dm.remove(DEV_LIGHT, 6));
    CHECK(dm.remove(DEV_LIGHT, 2));
    CHECK(dm.add(new FakeDevice(DEV_LIGHT, "China Light")) == 11);

    CHECK(dm.getByType(DEV_LIGHT).size() == 9);
    CHECK(dm.find(DEV_LIGHT, 6) == NULL);
    CHECK(dm.find(DEV_LIGHT, 11) != NULL);
}

static void testRemoveAndFindMissing() {
    cout << "testRemoveAndFindMissing" << endl;
    DeviceManager dm;
    dm.add(new FakeDevice(DEV_LIGHT, "Light"));

    CHECK(!dm.remove(DEV_LIGHT, 99));   // olmayan id
    CHECK(!dm.remove(DEV_TV, 1));       // id var ama tür farklı
    CHECK(dm.find(DEV_TV, 1) == NULL);

    CHECK(dm.remove(DEV_LIGHT, 1));     // var olanı sil
    CHECK(!dm.remove(DEV_LIGHT, 1));    // ikinci kez silinemez
    CHECK(dm.getAll().empty());
}

// Senaryo adım 27: cihaz bozulunca observer'a haber gider.
static void testFailureObserver() {
    cout << "testFailureObserver" << endl;
    RecordingObserver obs;
    DeviceManager dm;
    dm.setFailureObserver(&obs);
    dm.add(new FakeDevice(DEV_LIGHT, "Light"));
    dm.add(new FakeDevice(DEV_LIGHT, "Light"));

    dm.find(DEV_LIGHT, 2)->setInactive();
    CHECK(obs.calls == 1);
    CHECK(obs.lastId == 2);
    CHECK(!dm.find(DEV_LIGHT, 2)->isActive());

    dm.find(DEV_LIGHT, 2)->setInactive();   // zaten bozuk: tekrar bildirilmez
    CHECK(obs.calls == 1);
}

// Observer cihazlardan sonra verilirse mevcut cihazlar da bağlanmalı.
static void testObserverSetLater() {
    cout << "testObserverSetLater" << endl;
    RecordingObserver first;
    RecordingObserver second;
    DeviceManager dm;
    dm.add(new FakeDevice(DEV_LIGHT, "Light"));   // observer'dan önce eklendi
    dm.setFailureObserver(&first);
    dm.setFailureObserver(&second);               // eski observer ayrılmalı

    dm.find(DEV_LIGHT, 1)->setInactive();
    CHECK(first.calls == 0);
    CHECK(second.calls == 1);
}

void runDeviceManagerTests() {
    cout << "[DeviceManager]" << endl;
    testIdsArePerType();
    testRemovedIdsAreNotReused();
    testRemoveAndFindMissing();
    testFailureObserver();
    testObserverSetLater();
}
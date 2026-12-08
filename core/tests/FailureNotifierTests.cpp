#include <iostream>
#include <sstream>
#include <string>
#include "TestFramework.h"
#include "FakeDevices.h"
#include "DeviceManager.h"
#include "DeviceLabel.h"
#include "FailureNotifier.h"

using namespace std;

// Varsayılan bildirim türü Log olmalı.
static void testDefaultIsLog() {
    cout << "testDefaultIsLog" << endl;
    ostringstream out;
    FailureNotifier notifier(out);
    DeviceManager dm;
    dm.setFailureObserver(&notifier);
    dm.add(new FakeDevice(DEV_LIGHT, "Chandelier"));
    dm.add(new FakeDevice(DEV_LIGHT, "Chandelier"));

    CHECK(notifier.getType() == NOTIFY_LOG);
    dm.find(DEV_LIGHT, 2)->setInactive();
    CHECK(out.str() == "A log message is written (Light 2 failure).\n");
}

// Senaryo adım 27: Light 2 bozulur, bildirim SMS.
static void testScenarioStep27Sms() {
    cout << "testScenarioStep27Sms" << endl;
    ostringstream out;
    FailureNotifier notifier(out);
    DeviceManager dm;
    dm.setFailureObserver(&notifier);
    dm.add(new FakeDevice(DEV_LIGHT, "Chandelier"));
    dm.add(new FakeDevice(DEV_LIGHT, "Chandelier"));

    notifier.setType(NOTIFY_SMS);
    dm.find(DEV_LIGHT, 2)->setInactive();

    CHECK(out.str() == "A SMS is sent (Light 2 failure).\n");
    CHECK(notifier.getType() == NOTIFY_SMS);
    CHECK(!dm.find(DEV_LIGHT, 2)->isActive());
}

static void testAlarmNotification() {
    cout << "testAlarmNotification" << endl;
    ostringstream out;
    FailureNotifier notifier(out);
    DeviceManager dm;
    dm.setFailureObserver(&notifier);
    dm.add(new FakeDevice(DEV_CAMERA, "Camera"));

    notifier.setType(NOTIFY_ALARM);
    dm.find(DEV_CAMERA, 1)->setInactive();
    CHECK(out.str() == "The alarm is activated (Camera 1 failure).\n");
}

// Bildirim türü değişince observer bağlantıları bozulmamalı.
static void testSwitchTypeKeepsObservers() {
    cout << "testSwitchTypeKeepsObservers" << endl;
    ostringstream out;
    FailureNotifier notifier(out);
    DeviceManager dm;
    dm.setFailureObserver(&notifier);
    dm.add(new FakeDevice(DEV_LIGHT, "Chandelier"));
    dm.add(new FakeDevice(DEV_LIGHT, "Chandelier"));

    notifier.setType(NOTIFY_SMS);
    dm.find(DEV_LIGHT, 1)->setInactive();
    notifier.setType(NOTIFY_ALARM);
    dm.find(DEV_LIGHT, 2)->setInactive();

    CHECK(out.str() == "A SMS is sent (Light 1 failure).\n"
                       "The alarm is activated (Light 2 failure).\n");
}

static void testDeviceLabel() {
    cout << "testDeviceLabel" << endl;
    DeviceManager dm;
    dm.add(new FakeDevice(DEV_TV, "Samsung"));
    dm.add(new FakeDevice(DEV_TV, "Samsung"));
    dm.add(new FakeDevice(DEV_TV, "LG"));

    CHECK(deviceLabel(*dm.find(DEV_TV, 3)) == "TV 3");
    CHECK(deviceTypeName(DEV_DETECTOR) == "Smoke and Gas Detector");
}

void runFailureNotifierTests() {
    cout << "[FailureNotifier]" << endl;
    testDefaultIsLog();
    testScenarioStep27Sms();
    testAlarmNotification();
    testSwitchTypeKeepsObservers();
    testDeviceLabel();
}
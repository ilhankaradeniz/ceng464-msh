// EmergencyDispatcher: sensör olaylarını acil durum akışlarına bağlar (integrator).
#include <ostream>
#include <string>
#include <vector>
#include "DetectionFlow.h"
#include "Device.h"
#include "DeviceLabel.h"
#include "EmergencyDispatcher.h"
#include "SecurityFlow.h"
#include "SmartHome.h"

EmergencyDispatcher::EmergencyDispatcher(SmartHome& home, Timer& timer, std::ostream& out)
    : home_(home), timer_(timer), out_(out) {}

EmergencyDispatcher::~EmergencyDispatcher() {
    // Sadece hâlâ evde olan sensörler: silinmiş bir cihaza dokunulmaz
    const DeviceType sensorTypes[] = { DEV_CAMERA, DEV_DETECTOR };
    for (int t = 0; t < 2; ++t) {
        std::vector<Device*> devices = home_.getDevices(sensorTypes[t]);
        for (std::vector<Device*>::size_type i = 0; i < devices.size(); ++i) {
            Sensor* sensor = dynamic_cast<Sensor*>(devices[i]);
            if (sensor != NULL) {
                sensor->removeSensorListener(this);
            }
        }
    }
}

void EmergencyDispatcher::watch(Device& device) {
    // Device ile Sensor ayrı base class'lar: çapraz dönüşüm için dynamic_cast gerekir
    Sensor* sensor = dynamic_cast<Sensor*>(&device);
    if (sensor != NULL) {
        sensor->addSensorListener(this);
    }
}

void EmergencyDispatcher::onSensorEvent(Device& sensor, SensorEvent event) {
    // Akış sırasında evde olan ışıklar (silinenler dahil değil: senaryo adım 26 "except 6")
    std::vector<Device*> lights = home_.getDevices(DEV_LIGHT);
    std::string by = " detected by " + deviceLabel(sensor) + ".";

    if (event == SENSOR_MOTION) {
        SecurityFlow flow(timer_, out_);
        flow.run("Motion" + by, lights);
    } else {
        DetectionFlow flow(timer_, out_);
        flow.run((event == SENSOR_SMOKE ? "Smoke" : "Gas") + by, lights);
    }

    // Akış bitti: sensör bir sonraki algılamaya hazır
    Sensor* s = dynamic_cast<Sensor*>(&sensor);
    if (s != NULL) {
        s->resetTrigger();
    }
}

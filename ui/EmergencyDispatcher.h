#ifndef MSH_EMERGENCY_DISPATCHER_H
#define MSH_EMERGENCY_DISPATCHER_H

#include <iosfwd>
#include "Sensor.h"

class Device;
class SmartHome;
class Timer;

// Köprü (integrator): devices'taki sensörleri (Camera, SmokeGasDetector, Dev 1)
// ui'daki acil durum akışlarına (SecurityFlow, DetectionFlow, Dev 3) bağlar.
// Observer: sensör bir şey algılayınca onSensorEvent() çağrılır.
//   SENSOR_MOTION        -> SecurityFlow  (REQ13, senaryo adım 26)
//   SENSOR_SMOKE / _GAS  -> DetectionFlow (REQ14-16, senaryo adım 25)
// Ömür: SmartHome'dan önce yok edilmelidir (Menu'nün üyesi olarak tutulur).
class EmergencyDispatcher : public SensorListener {
public:
    EmergencyDispatcher(SmartHome& home, Timer& timer, std::ostream& out);

    // Dinlediği bütün sensörlerden kendini çıkarır: sensörlerde sarkan işaretçi kalmaz.
    virtual ~EmergencyDispatcher();

    // Cihaz bir sensörse dinlemeye başlar, değilse hiçbir şey yapmaz.
    // Menü her addDevice()'tan sonra çağırır: Prototype kopyaları listener'sız başlar.
    void watch(Device& device);

    // SensorListener arayüzü: olaya göre akışı seçer ve çalıştırır.
    virtual void onSensorEvent(Device& sensor, SensorEvent event);

private:
    EmergencyDispatcher(const EmergencyDispatcher&);
    EmergencyDispatcher& operator=(const EmergencyDispatcher&);

    SmartHome& home_;
    Timer& timer_;
    std::ostream& out_;
};

#endif

#ifndef MSH_SENSOR_H
#define MSH_SENSOR_H

#include <vector>

class Device;

// Sensörün algıladığı olay türleri (senaryo adım 25: duman, adım 26: hareket).
enum SensorEvent {
    SENSOR_SMOKE,
    SENSOR_GAS,
    SENSOR_MOTION
};

// Observer arayüzü: sensör bir şey algılayınca haber alır.
// Güvenlik ve algılama akışları (ui, Dev 3) bunu uygular.
class SensorListener {
public:
    virtual ~SensorListener() {}
    virtual void onSensorEvent(Device& sensor, SensorEvent event) = 0;
};

// Algılama yapan cihazların ortak kısmı (Camera, Detector). Tetikleyici sensörün
// kendisindedir: detectMotion(), detectSmoke(), detectGas() bu sınıfın trigger()'ını
// çağırır, o da bütün listener'lara haber verir.
class Sensor {
public:
    virtual ~Sensor();

    void addSensorListener(SensorListener* listener);
    void removeSensorListener(SensorListener* listener);

    // Sensörün çıktısı: son algılamadan beri tetiklenmiş mi
    bool isTriggered() const;
    // Akış bitince (örneğin kullanıcı alarmı onaylayınca) çağrılır
    virtual void resetTrigger();

protected:
    Sensor();

    // triggered_ true olur ve listener'lara haber verilir
    void trigger(Device& self, SensorEvent event);
    // Prototype yardımcısı: kopya listener'sız ve tetiklenmemiş başlar
    void resetSensorCopy();

private:
    bool triggered_;
    std::vector<SensorListener*> listeners_;
};

#endif

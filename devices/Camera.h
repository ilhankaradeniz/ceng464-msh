#ifndef MSH_CAMERA_H
#define MSH_CAMERA_H

#include <iosfwd>
#include <string>
#include "Device.h"
#include "Sensor.h"

// Kamera base class. Marka alt sınıfları: HikvisionCamera, XiaomiCamera.
// Ayarlar (adım 7): motion detection, FPS, night vision. Prototype ile kopyalanır (adım 8).
// Sensördür: detectMotion() hareket algılandığında listener'lara haber verir (adım 26).
class Camera : public Device, public Sensor {
public:
    virtual ~Camera();

    bool isMotionDetection() const;
    int getFps() const;
    bool hasNightVision() const;

    virtual void configure(std::istream& in, std::ostream& out);

    // Adım 26: hareket algılandı. Kamera bozuksa, kapalıysa ya da motion detection
    // OFF ise algılamaz ve false döner. Algılarsa SENSOR_MOTION olayı gönderir.
    bool detectMotion();

    // Sadece cihaza özel ayarlar: "Motion detection: ON, FPS: 24, Night vision: Yes".
    virtual std::string getInfo() const;

protected:
    Camera(const std::string& name, bool motionDetection, int fps, bool nightVision);

    // Prototype yardımcısı: kopyanın id, güç, observer ve sensör durumunu sıfırlar.
    void resetCopyState();

private:
    bool motionDetection_;
    int fps_;
    bool nightVision_;
};

class HikvisionCamera : public Camera {
public:
    HikvisionCamera();
    virtual ~HikvisionCamera();
    virtual Device* clone() const;
};

class XiaomiCamera : public Camera {
public:
    XiaomiCamera();
    virtual ~XiaomiCamera();
    virtual Device* clone() const;
};

#endif

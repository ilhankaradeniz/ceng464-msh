#ifndef MSH_CAMERA_H
#define MSH_CAMERA_H

#include <iosfwd>
#include <string>
#include "Device.h"

class Camera : public Device {
public:
    Camera(const std::string& name, bool motionDetection, int fps, bool nightVision);
    virtual ~Camera();

    bool isMotionDetection() const;
    int getFps() const;
    bool hasNightVision() const;
    virtual Device* clone() const;

    virtual void configure(std::istream& in, std::ostream& out);

    // Sadece cihaza özel ayarlar: "Motion detection: ON, FPS: 24, Night vision: Yes".
    virtual std::string getInfo() const;

private:
    bool motionDetection_;
    int fps_;
    bool nightVision_;
};

#endif
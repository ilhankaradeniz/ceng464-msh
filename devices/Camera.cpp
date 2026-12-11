#include <cctype>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include "Camera.h"
#include "ConfigInput.h"

Camera::Camera(const std::string& name, bool motionDetection, int fps, bool nightVision)
    : Device(DEV_CAMERA, name), motionDetection_(motionDetection), fps_(fps),
      nightVision_(nightVision) {}

Camera::~Camera() {}

bool Camera::isMotionDetection() const { return motionDetection_; }
int Camera::getFps() const { return fps_; }
bool Camera::hasNightVision() const { return nightVision_; }

void Camera::resetCopyState() {
    id_ = 0;                // id'yi DeviceManager verecek
    on_ = false;            // yeni cihaz kapalı başlar
    active_ = true;         // bozuk cihazın kopyası sağlam başlar
    observers_.clear();     // observer'ı DeviceManager kendisi bağlar
    resetSensorCopy();      // listener'ı akışlar kendisi bağlar
}

bool Camera::detectMotion() {
    if (!active_ || !on_ || !motionDetection_) {
        return false;
    }
    trigger(*this, SENSOR_MOTION);
    return true;
}

std::string Camera::getInfo() const {
    std::ostringstream out;
    out << "Motion detection: " << (motionDetection_ ? "ON" : "OFF")
        << ", FPS: " << fps_
        << ", Night vision: " << (nightVision_ ? "Yes" : "No");
    return out.str();
}

static bool parseBool(const std::string& text, bool& result) {
    std::string s;
    for (std::string::size_type i = 0; i < text.size(); ++i) {
        s += static_cast<char>(std::tolower(static_cast<unsigned char>(text[i])));
    }
    if (s == "on" || s == "yes" || s == "y" || s == "1") {
        result = true;
        return true;
    }
    if (s == "off" || s == "no" || s == "n" || s == "0") {
        result = false;
        return true;
    }
    return false;
}

void Camera::configure(std::istream& in, std::ostream& out) {
    std::string value;

    for (;;) {
        if (!askText(in, out, "Camera motion detection (on/off)",
                     motionDetection_ ? "on" : "off", value)) {
            return;
        }
        bool b = false;
        if (parseBool(value, b)) {
            motionDetection_ = b;
            break;
        }
        out << "Invalid value. Enter on or off." << std::endl;
    }

    // FPS
    for (;;) {
        std::ostringstream def;
        def << fps_;
        if (!askText(in, out, "Camera FPS (1-120)", def.str(), value)) {
            return;
        }
        char* end = NULL;
        long n = std::strtol(value.c_str(), &end, 10);
        if (end != value.c_str() && *end == '\0' && n >= 1 && n <= 120) {
            fps_ = static_cast<int>(n);
            break;
        }
        out << "Invalid value. Enter a number between 1 and 120." << std::endl;
    }

    for (;;) {
        if (!askText(in, out, "Camera night vision (yes/no)",
                     nightVision_ ? "yes" : "no", value)) {
            return;
        }
        bool b = false;
        if (parseBool(value, b)) {
            nightVision_ = b;
            return;
        }
        out << "Invalid value. Enter yes or no." << std::endl;
    }
}

HikvisionCamera::HikvisionCamera() : Camera("Hikvision DS-2CD1043", true, 24, true) {}
HikvisionCamera::~HikvisionCamera() {}

Device* HikvisionCamera::clone() const {
    HikvisionCamera* copy = new HikvisionCamera(*this);   // config birlikte kopyalanır
    copy->resetCopyState();
    return copy;
}

XiaomiCamera::XiaomiCamera() : Camera("Xiaomi C200", true, 24, true) {}
XiaomiCamera::~XiaomiCamera() {}

Device* XiaomiCamera::clone() const {
    XiaomiCamera* copy = new XiaomiCamera(*this);
    copy->resetCopyState();
    return copy;
}

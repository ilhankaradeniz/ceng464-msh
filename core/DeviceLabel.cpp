#include <sstream>
#include "DeviceLabel.h"

using namespace std;

string deviceTypeName(DeviceType type) {
    switch (type) {
    case DEV_LIGHT:    return "Light";
    case DEV_CAMERA:   return "Camera";
    case DEV_TV:       return "TV";
    case DEV_DETECTOR: return "Smoke and Gas Detector";
    case DEV_SOUND:    return "Music System";
    case DEV_ALARM:    return "Alarm";
    }
    return "Device";
}

string deviceLabel(const Device& device) {
    ostringstream out;
    out << deviceTypeName(device.getType()) << " " << device.getId();
    return out.str();
}
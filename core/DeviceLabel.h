#ifndef MSH_DEVICE_LABEL_H
#define MSH_DEVICE_LABEL_H

#include <string>
#include "Device.h"

// Türün ekranda görünen adı: DEV_LIGHT -> "Light"
std::string deviceTypeName(DeviceType type);

// Tür adı ve id: "Light 2" (senaryodaki mesajlar için)
std::string deviceLabel(const Device& device);

#endif
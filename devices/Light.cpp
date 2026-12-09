#include <sstream>
#include "Light.h"

Light::Light(const std::string& name, const std::string& color, int illum)
    : Device(DEV_LIGHT, name), color_(color), illum_(illum) {}

Light::~Light() {}

const std::string& Light::getColor() const { return color_; }
int Light::getIllum() const { return illum_; }

Device* Light::clone() const {
    Light* copy = new Light(*this);   // config birlikte kopyalanır
    copy->id_ = 0;                    // id'yi DeviceManager verecek
    copy->on_ = false;                // yeni cihaz kapalı başlar
    copy->observers_.clear();         // observer'ı DeviceManager kendisi bağlar
    return copy;
}

std::string Light::getInfo() const {
    std::ostringstream out;
    out << name_ << ", " << color_ << ", " << illum_ << "%";
    return out.str();
}
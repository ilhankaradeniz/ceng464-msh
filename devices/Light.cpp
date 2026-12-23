#include <cstdlib>
#include <iostream>
#include <sstream>
#include "ConfigInput.h"
#include "Light.h"

Light::Light(const std::string& brandModel, const std::string& label,
             const std::string& color, int illum)
    : Device(DEV_LIGHT, brandModel), label_(label), color_(color), illum_(illum) {}

Light::~Light() {}

const std::string& Light::getLabel() const { return label_; }
const std::string& Light::getColor() const { return color_; }
int Light::getIllum() const { return illum_; }

void Light::resetCopyState() {
    id_ = 0;                // id'yi DeviceManager verecek
    on_ = false;            // yeni cihaz kapalı başlar
    active_ = true;         // bozuk cihazın kopyası sağlam başlar
    observers_.clear();     // observer'ı DeviceManager kendisi bağlar
}

std::string Light::getInfo() const {
    std::ostringstream out;
    out << label_ << ", " << color_ << ", " << illum_ << "%";
    return out.str();
}

void Light::configure(std::istream& in, std::ostream& out) {
    std::string value;

    if (!askText(in, out, "Light name", label_, value)) {
        return;
    }
    label_ = value;

    if (!askText(in, out, "Light color", color_, value)) {
        return;
    }
    color_ = value;

    for (;;) {
        std::ostringstream def;
        def << illum_;
        if (!askText(in, out, "Light illum (0-100)", def.str(), value)) {
            return;
        }
        if (!value.empty() && value[value.size() - 1] == '%') {
            value.erase(value.size() - 1);   // "80%" da kabul edilir
        }

        char* end = NULL;
        long n = std::strtol(value.c_str(), &end, 10);
        if (end != value.c_str() && *end == '\0' && n >= 0 && n <= 100) {
            illum_ = static_cast<int>(n);
            return;
        }

        out << "Invalid value. Enter a number between 0 and 100." << std::endl;
    }
}

PhilipsLight::PhilipsLight(const std::string& label, const std::string& color, int illum)
    : Light("Philips Hue White A60", label, color, illum) {}
PhilipsLight::~PhilipsLight() {}

Device* PhilipsLight::clone() const {
    PhilipsLight* copy = new PhilipsLight(*this);   // config birlikte kopyalanır
    copy->resetCopyState();
    return copy;
}

OsramLight::OsramLight(const std::string& label, const std::string& color, int illum)
    : Light("Osram LED Star A60", label, color, illum) {}
OsramLight::~OsramLight() {}

Device* OsramLight::clone() const {
    OsramLight* copy = new OsramLight(*this);
    copy->resetCopyState();
    return copy;
}

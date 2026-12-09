#include <cstdlib>
#include <iostream>
#include <sstream>
#include "Light.h"

Light::Light(const std::string& name, const std::string& color, int illum)
    : Device(DEV_LIGHT, name), color_(color), illum_(illum) {}

Light::~Light() {}

const std::string& Light::getColor() const { return color_; }
int Light::getIllum() const { return illum_; }

Device* Light::clone() const {
    Light* copy = new Light(*this);   // config birlikte kopyalanır
    copy->active_ = true;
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

// Boş satır girilirse def döner. Giriş biterse false döner.
static bool askText(std::istream& in, std::ostream& out, const std::string& label,
                    const std::string& def, std::string& result) {
    out << label << " [" << def << "]: ";
    std::string line;
    if (!std::getline(in, line)) {
        return false;
    }
    result = line.empty() ? def : line;
    return true;
}

void Light::configure(std::istream& in, std::ostream& out) {
    std::string value;

    if (!askText(in, out, "Light name", name_, value)) {
        return;
    }
    name_ = value;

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
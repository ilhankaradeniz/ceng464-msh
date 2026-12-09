#include <iostream>
#include "ChinaLightAdapter.h"

ChinaLightAdapter::ChinaLightAdapter(const std::string& name, const std::string& color, int illum)
    : Light(name, color, illum) {
    syncLevel();
}

ChinaLightAdapter::~ChinaLightAdapter() {}

int ChinaLightAdapter::percentToLevel(int percent) {
    return (percent * 255 + 50) / 100;
}

void ChinaLightAdapter::syncLevel() {
    light_.setLevel(percentToLevel(getIllum()));
}

bool ChinaLightAdapter::powerOn() {
    if (!Light::powerOn()) {
        return false;
    }
    light_.switchOn();
    return true;
}

bool ChinaLightAdapter::powerOff() {
    if (!Light::powerOff()) {
        return false;
    }
    light_.switchOff();
    return true;
}

Device* ChinaLightAdapter::clone() const {
    ChinaLightAdapter* copy = new ChinaLightAdapter(*this);   // config ve ChinaLight birlikte kopyalanır
    copy->id_ = 0;                    // id'yi DeviceManager verecek
    copy->on_ = false;                // yeni cihaz kapalı başlar
    copy->active_ = true; 
    copy->light_.switchOff();
    copy->observers_.clear();         // observer'ı DeviceManager kendisi bağlar
    return copy;
}

void ChinaLightAdapter::configure(std::istream& in, std::ostream& out) {
    Light::configure(in, out);        // name, color, illum sorulur
    syncLevel();                      // yeni parlaklık ChinaLight'a aktarılır
}

std::string ChinaLightAdapter::getInfo() const {
    return Light::getInfo() + ", " + light_.getConnectorType();
}

const ChinaLight& ChinaLightAdapter::getConnector() const { return light_; }
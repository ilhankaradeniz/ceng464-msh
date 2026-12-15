#include "ChinaLight.h"

ChinaLight::ChinaLight() : switchedOn_(false), level_(0) {}

void ChinaLight::switchOn() { switchedOn_ = true; }
void ChinaLight::switchOff() { switchedOn_ = false; }
bool ChinaLight::isSwitchedOn() const { return switchedOn_; }

void ChinaLight::setLevel(int level) {
    if (level < 0) {
        level = 0;
    }
    if (level > 255) {
        level = 255;
    }
    level_ = level;
}

int ChinaLight::getLevel() const { return level_; }

std::string ChinaLight::getConnectorType() const { return "China connector"; }
std::string ChinaLight::getBrandModel() const { return "Opple LED A60"; }
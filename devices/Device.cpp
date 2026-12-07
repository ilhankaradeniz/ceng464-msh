// GEÇİCİ İSKELET: Developer 1 bu dosyanın içini dolduracak.
#include "Device.h"

Device::Device(DeviceType type, const std::string& name)
    : id_(0), type_(type), name_(name), on_(false), active_(true) {}

Device::~Device() {}



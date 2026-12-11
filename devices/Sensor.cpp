#include <algorithm>
#include <cstddef>
#include "Sensor.h"

Sensor::Sensor() : triggered_(false) {}
Sensor::~Sensor() {}

void Sensor::addSensorListener(SensorListener* listener) {
    if (listener == NULL) {
        return;
    }
    if (std::find(listeners_.begin(), listeners_.end(), listener) == listeners_.end()) {
        listeners_.push_back(listener);
    }
}

void Sensor::removeSensorListener(SensorListener* listener) {
    listeners_.erase(std::remove(listeners_.begin(), listeners_.end(), listener),
                     listeners_.end());
}

bool Sensor::isTriggered() const { return triggered_; }
void Sensor::resetTrigger() { triggered_ = false; }

void Sensor::trigger(Device& self, SensorEvent event) {
    triggered_ = true;
    // Kopya üzerinde dolaşılır: listener kendini çıkarırsa liste bozulmaz
    std::vector<SensorListener*> listeners(listeners_);
    for (std::vector<SensorListener*>::size_type i = 0; i < listeners.size(); ++i) {
        listeners[i]->onSensorEvent(self, event);
    }
}

void Sensor::resetSensorCopy() {
    triggered_ = false;
    listeners_.clear();
}

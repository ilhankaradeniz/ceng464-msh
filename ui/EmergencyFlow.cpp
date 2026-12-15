// EmergencyFlow: güvenlik ve algılama akışlarının ortak iskeleti (Template Method, Dev 3).
#include <ostream>
#include "Alarm.h"
#include "Device.h"
#include "EmergencyFlow.h"
#include "Logger.h"
#include "Timer.h"

EmergencyFlow::EmergencyFlow(Timer& timer, std::ostream& out)
    : timer_(timer), out_(out) {}

EmergencyFlow::~EmergencyFlow() {}

bool EmergencyFlow::run(const std::string& reason, const std::vector<Device*>& lights) {
    Logger& logger = Logger::getInstance();
    out_ << reason << std::endl;
    logger.log(getName() + " started: " + reason);

    // Işıkların önceki durumu: akış bitince geri yüklenir
    std::vector<bool> wasOn;
    for (std::vector<Device*>::size_type i = 0; i < lights.size(); ++i) {
        wasOn.push_back(lights[i]->isOn());
    }

    // Sabit sıra: bir adım kesilirse sonrakiler atlanır
    bool stopped = soundAlarm();
    if (!stopped) {
        stopped = useLights(lights);
    }
    if (!stopped) {
        callForHelp();
    }

    Alarm::getInstance().deactivate();
    for (std::vector<Device*>::size_type i = 0; i < lights.size(); ++i) {
        if (wasOn[i]) {
            lights[i]->powerOn();
        } else {
            lights[i]->powerOff();
        }
    }

    if (stopped) {
        out_ << getName() << " stopped by the user." << std::endl;
        logger.log(getName() + " stopped by the user");
    } else {
        logger.log(getName() + " finished");
    }
    return stopped;
}

Timer& EmergencyFlow::timer() { return timer_; }
std::ostream& EmergencyFlow::out() { return out_; }

void EmergencyFlow::setLights(const std::vector<Device*>& lights, bool on) {
    for (std::vector<Device*>::size_type i = 0; i < lights.size(); ++i) {
        if (on) {
            lights[i]->powerOn();    // bozuk ışık false döner ve kapalı kalır
        } else {
            lights[i]->powerOff();
        }
    }
}

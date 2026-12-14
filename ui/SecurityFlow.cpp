// SecurityFlow: hareket algılanınca alarm -> ışıklar -> polis (REQ13, Dev 3).
#include <ostream>
#include "Alarm.h"
#include "SecurityFlow.h"
#include "Timer.h"

SecurityFlow::SecurityFlow(Timer& timer, std::ostream& out, int alarmSeconds, int lightSeconds)
    : EmergencyFlow(timer, out), alarmSeconds_(alarmSeconds), lightSeconds_(lightSeconds) {}

SecurityFlow::~SecurityFlow() {}

std::string SecurityFlow::getName() const { return "Security sequence"; }

bool SecurityFlow::soundAlarm() {
    Alarm& alarm = Alarm::getInstance();
    alarm.activate();
    out() << "The alarm rings for " << alarmSeconds_ << " seconds." << std::endl;
    timer().wait(alarmSeconds_);
    alarm.deactivate();
    return false;   // kesilemez
}

bool SecurityFlow::useLights(const std::vector<Device*>& lights) {
    setLights(lights, true);
    out() << "All lights are on for " << lightSeconds_ << " seconds." << std::endl;
    timer().wait(lightSeconds_);
    return false;   // kesilemez
}

void SecurityFlow::callForHelp() {
    out() << "A call is placed to Police." << std::endl;
}

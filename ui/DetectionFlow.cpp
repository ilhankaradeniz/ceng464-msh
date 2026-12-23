// DetectionFlow: duman/gaz algılanınca alarm -> yanıp sönen ışıklar -> itfaiye (REQ14-16, Dev 3).
#include <ostream>
#include "Alarm.h"
#include "DetectionFlow.h"
#include "Timer.h"

DetectionFlow::DetectionFlow(Timer& timer, std::ostream& out, int alarmSeconds, int blinkCount)
    : EmergencyFlow(timer, out), alarmSeconds_(alarmSeconds), blinkCount_(blinkCount) {}

DetectionFlow::~DetectionFlow() {}

std::string DetectionFlow::getName() const { return "Detection sequence"; }

bool DetectionFlow::soundAlarm() {
    // Alarm akış bitene kadar çalar, run() durdurur
    Alarm::getInstance().activate();
    out() << "The alarm rings for " << alarmSeconds_
          << " seconds. Press Enter to acknowledge." << std::endl;
    return timer().waitForKey(alarmSeconds_);   // REQ14: süre dolmadan onay
}

bool DetectionFlow::useLights(const std::vector<Device*>& lights) {
    out() << "The alarm is not acknowledged. The lights are blinking."
          << " Press Enter to stop." << std::endl;
    // REQ15: 1 sn aralıkla aç, kapat
    bool on = true;
    for (int i = 0; i < blinkCount_; ++i) {
        setLights(lights, on);
        out() << (on ? "Lights ON" : "Lights OFF") << std::endl;
        if (timer().waitForKey(1)) {
            return true;
        }
        on = !on;
    }
    return false;
}

void DetectionFlow::callForHelp() {
    out() << "A call is placed to Fire Station." << std::endl;   // REQ16
}

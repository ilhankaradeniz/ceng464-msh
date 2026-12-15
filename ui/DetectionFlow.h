#ifndef MSH_DETECTION_FLOW_H
#define MSH_DETECTION_FLOW_H

#include "EmergencyFlow.h"

// Algılama sistemi (REQ14-16, senaryo adım 25). Duman ya da gaz algılanınca:
// alarm 10 sn çalar -> onaylanmazsa ışıklar 1 sn aralıkla yanıp söner ->
// yine onaylanmazsa itfaiye aranır. Kullanıcı Enter'a basarak akışı her an keser.
class DetectionFlow : public EmergencyFlow {
public:
    // blinkCount: ışıkların kaç kez açılıp kapanacağı (her biri 1 sn sürer).
    DetectionFlow(Timer& timer, std::ostream& out, int alarmSeconds = 10, int blinkCount = 10);
    virtual ~DetectionFlow();

protected:
    virtual std::string getName() const;
    virtual bool soundAlarm();
    virtual bool useLights(const std::vector<Device*>& lights);
    virtual void callForHelp();

private:
    int alarmSeconds_;
    int blinkCount_;
};

#endif

#ifndef MSH_SECURITY_FLOW_H
#define MSH_SECURITY_FLOW_H

#include "EmergencyFlow.h"

// Güvenlik sistemi (REQ13, senaryo adım 26). Kamera hareket algılayınca:
// alarm 5 sn çalar -> bütün ışıklar 5 sn yanar -> polis aranır.
// Kullanıcı bu akışı kesemez.
class SecurityFlow : public EmergencyFlow {
public:
    SecurityFlow(Timer& timer, std::ostream& out, int alarmSeconds = 5, int lightSeconds = 5);
    virtual ~SecurityFlow();

protected:
    virtual std::string getName() const;
    virtual bool soundAlarm();
    virtual bool useLights(const std::vector<Device*>& lights);
    virtual void callForHelp();

private:
    int alarmSeconds_;
    int lightSeconds_;
};

#endif

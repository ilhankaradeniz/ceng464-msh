#ifndef MSH_EMERGENCY_FLOW_H
#define MSH_EMERGENCY_FLOW_H

#include <iosfwd>
#include <string>
#include <vector>

class Device;
class Timer;

// Güvenlik ve algılama akışlarının ortak iskeleti (Template Method, Dev 3).
// run() adımların sırasını sabitler: alarm -> ışıklar -> yardım çağrısı.
// Alt sınıflar (SecurityFlow, DetectionFlow) her adımın nasıl yapılacağını belirler.
class EmergencyFlow {
public:
    virtual ~EmergencyFlow();

    // Template method. reason ekrana ve log'a yazılır, örneğin
    // "Smoke detected by Smoke and Gas Detector 1.".
    // lights: evdeki ışıklar; çağıran SmartHome::getDevices(DEV_LIGHT) ile verir.
    // Akış bitince alarm durur ve ışıklar akıştan önceki açık/kapalı durumlarına döner.
    // Kullanıcı akışı keserse true, akış sonuna kadar giderse false döner.
    bool run(const std::string& reason, const std::vector<Device*>& lights);

protected:
    EmergencyFlow(Timer& timer, std::ostream& out);

    // Akışın adı, mesajlarda ve log'da kullanılır: "Security sequence".
    virtual std::string getName() const = 0;

    // Adımlar. true dönerse kullanıcı akışı kesmiştir, sonraki adımlar atlanır.
    virtual bool soundAlarm() = 0;
    virtual bool useLights(const std::vector<Device*>& lights) = 0;
    // Kimse akışı kesmezse son adım: polis ya da itfaiye aranır.
    virtual void callForHelp() = 0;

    // Alt sınıfların ortak yardımcıları
    Timer& timer();
    std::ostream& out();
    // Bütün ışıkları açar ya da kapatır. Bozuk (INACTIVE) ışık açılmaz.
    void setLights(const std::vector<Device*>& lights, bool on);

private:
    EmergencyFlow(const EmergencyFlow&);
    EmergencyFlow& operator=(const EmergencyFlow&);

    Timer& timer_;
    std::ostream& out_;
};

#endif

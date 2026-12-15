#ifndef MSH_SIMULATE_EVENT_COMMAND_H
#define MSH_SIMULATE_EVENT_COMMAND_H

#include "MenuCommand.h"

// [0] Simulate Event (LLR-UI-16, senaryo adım 25-27). Gerçek sensör olmadığı için
// olayları menüden tetikler:
//   (M)otion   kameraya detectMotion() dedirir     -> güvenlik akışı (adım 26)
//   (S)moke    dedektöre detectSmoke() dedirir     -> algılama akışı (adım 25)
//   (G)as      dedektöre detectGas() dedirir       -> algılama akışı
//   (F)ailure  bildirim türünü sorar, cihazı bozar -> Log/Alarm/SMS (adım 27, REQ9)
// Akışı komut başlatmaz: sensör olayı kendisi gönderir, EmergencyDispatcher akışı seçer.
class SimulateEventCommand : public MenuCommand {
public:
    SimulateEventCommand(SmartHome& home, Prompt& prompt);
    virtual std::string getTitle() const;
    virtual std::string execute();

private:
    std::string motion();
    std::string detection(bool smoke);
    std::string failure();
};

#endif

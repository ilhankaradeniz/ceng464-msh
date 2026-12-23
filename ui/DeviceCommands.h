#ifndef MSH_DEVICE_COMMANDS_H
#define MSH_DEVICE_COMMANDS_H

#include "MenuCommand.h"

class DeviceFactory;
class EmergencyDispatcher;

// [2] Add Device (REQ3, REQ5, REQ8, REQ10). Önce tür, sonra adet sorulur (LLR-UI-04).
// Cihazlar Dev 1'in factory'leriyle üretilir (Factory Method, Abstract Factory, Adapter).
// Birden fazla cihaz eklenirken ilk cihazın ayarı istenirse clone() ile kopyalanır
// (Prototype, LLR-UI-23). Sensörler (kamera, dedektör) acil durum akışlarına bağlanır.
class AddDeviceCommand : public MenuCommand {
public:
    AddDeviceCommand(SmartHome& home, Prompt& prompt, EmergencyDispatcher& dispatcher);
    virtual std::string getTitle() const;
    virtual std::string execute();

private:
    // Türe göre factory seçer (ışıkta konnektör, TV'de marka sorulur). İptalde NULL.
    // brand: mesajda kullanılan ek bilgi ("Samsung"), yoksa boş.
    const DeviceFactory* chooseFactory(DeviceType type, std::string& brand);

    EmergencyDispatcher& dispatcher_;
};

// [3] Remove Device: türün cihazları listelenir, id sorulur (REQ8, LLR-UI-12, LLR-UI-13)
class RemoveDeviceCommand : public MenuCommand {
public:
    RemoveDeviceCommand(SmartHome& home, Prompt& prompt);
    virtual std::string getTitle() const;
    virtual std::string execute();
};

// [4] Power On Device ve [5] Power Off Device (REQ6). on: true ise açar.
class PowerCommand : public MenuCommand {
public:
    PowerCommand(SmartHome& home, Prompt& prompt, bool on);
    virtual std::string getTitle() const;
    virtual std::string execute();

private:
    bool on_;
};

#endif

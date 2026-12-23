// Cihaz komutları: ekle, sil, aç, kapat (Command pattern, Dev 3).
#include <ostream>
#include <sstream>
#include "DeviceCommands.h"
#include "DeviceFactory.h"
#include "DeviceLabel.h"
#include "EmergencyDispatcher.h"
#include "Prompt.h"
#include "SmartHome.h"

// [2] Add Device ------------------------------------------------------------

AddDeviceCommand::AddDeviceCommand(SmartHome& home, Prompt& prompt,
                                   EmergencyDispatcher& dispatcher)
    : MenuCommand(home, prompt), dispatcher_(dispatcher) {}

std::string AddDeviceCommand::getTitle() const { return "Add Device"; }

const DeviceFactory* AddDeviceCommand::chooseFactory(DeviceType type, std::string& brand) {
    // Factory'lerin durumu yok: tek bir örnek yeter
    static const LightFactory light;
    static const ChinaLightFactory chinaLight;
    static const CameraFactory camera;
    static const SamsungTVFactory samsung;
    static const LGTVFactory lg;
    static const DetectorSystemFactory detector;
    static const SoundSystemFactory sound;

    char c = 0;
    switch (type) {
    case DEV_LIGHT:
        // Senaryo adım 30: farklı konnektörlü Çin ışığı Adapter ile eklenir
        if (!prompt().askLetter("Connector: (S)tandard or (C)hina [S]: ", "SC", 'S', c)) {
            return NULL;
        }
        return (c == 'C') ? static_cast<const DeviceFactory*>(&chinaLight) : &light;
    case DEV_TV:
        if (!prompt().askLetter("TV brand: (S)amsung or (L)G: ", "SL", 0, c)) {
            return NULL;
        }
        brand = (c == 'S') ? "Samsung" : "LG";
        return (c == 'S') ? static_cast<const DeviceFactory*>(&samsung) : &lg;
    case DEV_CAMERA:
        return &camera;
    case DEV_DETECTOR:
        return &detector;     // Abstract Factory: duman + gaz dedektörü tek cihaz
    default:
        return &sound;
    }
}

std::string AddDeviceCommand::execute() {
    DeviceType type = DEV_LIGHT;
    int count = 0;
    if (!prompt().askDeviceType(type) ||
        !prompt().askNumber("Quantity [1]: ", 1, 100, 1, count)) {
        return "Add Device cancelled";
    }
    std::string brand;
    const DeviceFactory* factory = chooseFactory(type, brand);
    if (factory == NULL) {
        return "Add Device cancelled";
    }

    // İlk cihaz: ayarları sorulur (senaryo adım 5, 7, 10)
    Device* first = factory->create();
    first->configure(prompt().in(), out());

    // REQ10: diğerlerine ilk cihazın ayarı kopyalansın mı
    bool copy = true;
    if (count > 1) {
        std::ostringstream question;
        question << "Copy the configuration of the first " << deviceTypeName(type)
                 << " to the other " << (count - 1) << "? (y/n) [y]: ";
        if (!prompt().askYesNo(question.str(), true, copy)) {
            delete first;
            return "Add Device cancelled";
        }
    }

    int firstId = home().addDevice(first);
    dispatcher_.watch(*first);      // sensörse acil durum akışlarına bağlanır
    int lastId = firstId;
    for (int i = 1; i < count; ++i) {
        Device* device = NULL;
        if (copy) {
            device = first->clone();          // Prototype (senaryo adım 6, 8)
        } else {
            out() << deviceTypeName(type) << " " << (i + 1) << " of " << count << ":" << std::endl;
            device = factory->create();
            device->configure(prompt().in(), out());
        }
        lastId = home().addDevice(device);
        dispatcher_.watch(*device);   // kopya listener'sız başlar, ayrıca bağlanır
    }

    // LLR-UI-13: "Light 1..10 added." / "Samsung TV added (TV 1)."
    std::ostringstream ids;
    ids << deviceTypeName(type) << " " << firstId;
    if (lastId != firstId) {
        ids << ".." << lastId;
    }
    std::string message = brand.empty() ? ids.str() + " added"
                                        : brand + " TV added (" + ids.str() + ")";
    out() << message << "." << std::endl;
    return message;
}

// [3] Remove Device ---------------------------------------------------------

RemoveDeviceCommand::RemoveDeviceCommand(SmartHome& home, Prompt& prompt)
    : MenuCommand(home, prompt) {}

std::string RemoveDeviceCommand::getTitle() const { return "Remove Device"; }

std::string RemoveDeviceCommand::execute() {
    DeviceType type = DEV_LIGHT;
    int id = 0;
    if (!prompt().askDeviceType(type) || !askId(type, id)) {
        return "Remove Device cancelled";
    }
    std::string message = label(type, id) +
                          (home().removeDevice(type, id) ? " removed" : " not found");
    out() << message << "." << std::endl;
    return message;
}

// [4] Power On / [5] Power Off ----------------------------------------------

PowerCommand::PowerCommand(SmartHome& home, Prompt& prompt, bool on)
    : MenuCommand(home, prompt), on_(on) {}

std::string PowerCommand::getTitle() const {
    return on_ ? "Power On Device" : "Power Off Device";
}

std::string PowerCommand::execute() {
    DeviceType type = DEV_LIGHT;
    int id = 0;
    if (!prompt().askDeviceType(type) || !askId(type, id)) {
        return getTitle() + " cancelled";
    }

    std::string name = label(type, id);
    std::string message;
    switch (on_ ? home().powerOn(type, id) : home().powerOff(type, id)) {
    case POWER_OK:
        message = name + (on_ ? " is powered on" : " is powered off");
        break;
    case POWER_NOT_FOUND:
        message = name + " not found";
        break;
    case POWER_CRITICAL:
        message = name + " cannot be powered off";      // REQ6: dedektör hep açık
        break;
    case POWER_INACTIVE:
        message = name + " is INACTIVE and cannot be powered on";
        break;
    }
    out() << message << "." << std::endl;
    return message;
}

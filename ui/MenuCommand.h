#ifndef MSH_MENU_COMMAND_H
#define MSH_MENU_COMMAND_H

#include <iosfwd>
#include <string>
#include "Device.h"

class Prompt;
class SmartHome;

// Command pattern (Dev 3): her menü seçeneği bir komut nesnesidir.
// MenuInvoker tuşa göre komutu bulur ve execute() çağırır; komut ne yapılacağını bilir,
// işi SmartHome (Facade) üzerinden yapar.
class MenuCommand {
public:
    virtual ~MenuCommand();

    // Menüde görünen ad: "Get Home Status"
    virtual std::string getTitle() const = 0;

    // Komutu çalıştırır ve log'a yazılacak tek satırı döndürür (LLR-COM-02),
    // örneğin "Light 6 removed".
    virtual std::string execute() = 0;

    // Menüden çıkış komutu mu (sadece Shutdown true döner)
    virtual bool isExit() const;

protected:
    MenuCommand(SmartHome& home, Prompt& prompt);

    SmartHome& home();
    Prompt& prompt();
    std::ostream& out();

    // "Light 2"
    static std::string label(DeviceType type, int id);
    // Status satırıyla aynı biçim: "Light 2: off INACTIVE - Chandelier, White, 80%"
    static std::string deviceLine(const Device& device);

    // Türün cihazlarını listeler ve id sorar (LLR-UI-12). Bu türden cihaz yoksa
    // ya da cevap geçersizse false döner.
    bool askId(DeviceType type, int& id);
    // Evdeki cihazı bulur, yoksa NULL.
    Device* findDevice(DeviceType type, int id);

private:
    MenuCommand(const MenuCommand&);
    MenuCommand& operator=(const MenuCommand&);

    SmartHome& home_;
    Prompt& prompt_;
};

#endif

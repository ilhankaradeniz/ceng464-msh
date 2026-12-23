#ifndef MSH_MENU_INVOKER_H
#define MSH_MENU_INVOKER_H

#include <iosfwd>
#include <string>
#include <vector>
#include "EmergencyDispatcher.h"
#include "Prompt.h"

class MenuCommand;
class SmartHome;
class Timer;

// Command pattern'in invoker'ı (Dev 3): menüyü gösterir, tuşu okur, komutu bulur
// ve çalıştırır (REQ1-3). Her işlemden sonra log'a bir satır yazar (REQ4) ve menüyü
// tekrar gösterir. Giriş ve çıkış akışı dışarıdan verilir: program std::cin/std::cout
// verir (Menu), testler senaryoyu yazılı girişle baştan sona çalıştırır.
class MenuInvoker {
public:
    MenuInvoker(SmartHome& home, std::istream& in, std::ostream& out, Timer& timer);
    ~MenuInvoker();

    // Shutdown seçilince ya da giriş bitince döner.
    void run();

private:
    MenuInvoker(const MenuInvoker&);
    MenuInvoker& operator=(const MenuInvoker&);

    void add(const std::string& key, MenuCommand* command);
    void showMenu();
    MenuCommand* find(const std::string& key) const;

    Prompt prompt_;
    // Sensör olaylarını akışlara bağlar. SmartHome'dan önce yok edilir (main'de
    // Menu, SmartHome'dan sonra oluşturulur).
    EmergencyDispatcher dispatcher_;
    std::vector<std::string> keys_;          // "1".."10", "0": menüdeki sıra
    std::vector<MenuCommand*> commands_;     // sahibi MenuInvoker
};

#endif

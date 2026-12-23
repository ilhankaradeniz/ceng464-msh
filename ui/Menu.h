#ifndef MSH_MENU_H
#define MSH_MENU_H

#include "ConsoleTimer.h"
#include "MenuInvoker.h"
#include "SmartHome.h"

// Ana menü döngüsü (REQ1-3). Menü seçenekleri Command pattern ile (Dev 3 uygular).
// Klavye (std::cin), ekran (std::cout) ve gerçek saatle MenuInvoker'ı çalıştırır.
class Menu {
public:
    explicit Menu(SmartHome& home);
    ~Menu();

    // Menüyü gösterir ve seçimleri işler. Kullanıcı 10 (Shutdown) seçince döner.
    void run();

private:
    Menu(const Menu&);
    Menu& operator=(const Menu&);

    SmartHome& home_;
    ConsoleTimer timer_;      // invoker_'dan önce oluşturulmalı: invoker_ onu kullanır
    MenuInvoker invoker_;
};

#endif

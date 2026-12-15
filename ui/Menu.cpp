// Menu: programın menüsü (Dev 3). Asıl döngü MenuInvoker'da; Menu onu klavye,
// ekran ve gerçek saatle çalıştırır.
#include <iostream>
#include "Menu.h"

Menu::Menu(SmartHome& home)
    : home_(home), timer_(), invoker_(home, std::cin, std::cout, timer_) {}

Menu::~Menu() {}

void Menu::run() {
    invoker_.run();
}

// GEÇİCİ İSKELET: Developer 3 bu dosyanın içini dolduracak.
#include <iostream>
#include "Menu.h"

Menu::Menu(SmartHome& home) : home_(home) {}
Menu::~Menu() {}

void Menu::run() {
    std::cout << "MY SWEET HOME (MSH)" << std::endl;
    std::cout << "[iskelet] Menu henuz yazilmadi." << std::endl;
}

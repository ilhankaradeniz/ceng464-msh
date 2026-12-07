#include <iostream>
#include "Logger.h"
#include "SmartHome.h"
#include "Menu.h"

int main() {
    // Adım 1: log dosyası açılışta oluşturulur (REQ4)
    Logger& logger = Logger::getInstance();
    if (!logger.open("msh.log")) {
        std::cerr << "Log dosyasi acilamadi: msh.log" << std::endl;
        return 1;
    }
    logger.log("MSH started");

    {
        SmartHome home;
        Menu menu(home);
        menu.run();
    }   // menu ve home burada yok edilir, log dosyası hâlâ açık

    // Menü 10: shutdown, log dosyası kapanışta kapatılır (REQ4)
    logger.log("MSH shutdown");
    logger.close();
    return 0;
}

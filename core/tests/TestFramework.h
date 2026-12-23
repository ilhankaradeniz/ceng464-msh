#ifndef MSH_CORE_TEST_FRAMEWORK_H
#define MSH_CORE_TEST_FRAMEWORK_H

#include <iostream>

// Sayaçlar test_main.cpp'de tanımlı, bütün test dosyaları aynılarını kullanır.
extern int g_checks;
extern int g_failures;

#define CHECK(cond)                                                     \
    do {                                                                \
        ++g_checks;                                                     \
        if (!(cond)) {                                                  \
            ++g_failures;                                               \
            std::cout << "  FAIL " << __FILE__ << ":" << __LINE__       \
                      << ": " #cond << std::endl;                       \
        }                                                               \
    } while (0)

// Test grupları: her biri kendi .cpp dosyasında
void runDeviceManagerTests();
void runStateHistoryTests();
void runModeTests();
void runFailureNotifierTests();
void runSmartHomeTests();

#endif
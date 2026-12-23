// core modülünün testleri (Developer 2).
#include <iostream>
#include "tests/TestFramework.h"

using namespace std;

// Sayaçların tek tanımı (TestFramework.h'de extern olarak bildirildi)
int g_checks = 0;
int g_failures = 0;

int main() {
    runDeviceManagerTests();
    runStateHistoryTests();
    runModeTests();
    runFailureNotifierTests();
    runSmartHomeTests();
    cout << (g_checks - g_failures) << "/" << g_checks << " kontrol gecti" << endl;
    return g_failures == 0 ? 0 : 1;
}
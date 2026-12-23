// ConsoleTimer: gerçek bekleme ve klavye yoklama (Dev 3).
// Windows ve Linux/macOS için ayrı kod vardır; ikisi de aynı Timer arayüzünü uygular.
#include <cstdio>
#include <iostream>
#include <string>
#include "ConsoleTimer.h"

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#include <windows.h>
#else
#include <sys/select.h>
#include <unistd.h>
#endif

ConsoleTimer::ConsoleTimer() : inputClosed_(false) {}
ConsoleTimer::~ConsoleTimer() {}

// Giriş klavyeden mi, yoksa dosyadan/pipe'tan mı geliyor
static bool inputIsTerminal() {
#ifdef _WIN32
    return _isatty(_fileno(stdin)) != 0;
#else
    return isatty(STDIN_FILENO) != 0;
#endif
}

// Yönlendirilmiş giriş (örneğin "msh < senaryo.txt"): satırlar zaten hazırdır,
// zamanlama anlamsızdır. Sıradaki satır boşsa kullanıcı Enter'a basmış sayılır ve
// satır tüketilir. Boş değilse o satır menünün sıradaki seçimidir, dokunulmaz.
static bool scriptedKeyPressed() {
    int c = std::cin.peek();
    if (c == '\r') {                 // Windows satır sonu "\r\n"
        std::cin.get();
        c = std::cin.peek();
    }
    if (c == '\n') {
        std::cin.get();
        return true;
    }
    return false;
}

bool ConsoleTimer::waitForKey(int seconds) {
    if (!inputIsTerminal()) {
        if (scriptedKeyPressed()) {
            return true;
        }
        wait(seconds);
        return false;
    }
    return waitForTerminalKey(seconds);
}

#ifdef _WIN32

void ConsoleTimer::wait(int seconds) {
    if (seconds > 0) {
        Sleep(static_cast<DWORD>(seconds) * 1000);
    }
}

bool ConsoleTimer::waitForTerminalKey(int seconds) {
    const int step = 50;   // ms: klavye bu aralıkla yoklanır
    for (int elapsed = 0; elapsed < seconds * 1000; elapsed += step) {
        if (_kbhit()) {
            // Basılan tuşları tüket, menü onları komut sanmasın
            while (_kbhit()) {
                _getch();
            }
            return true;
        }
        Sleep(step);
    }
    return false;
}

#else

void ConsoleTimer::wait(int seconds) {
    if (seconds <= 0) {
        return;
    }
    // sleep() bir sinyal gelirse erken döner ve kalan süreyi verir
    unsigned int left = static_cast<unsigned int>(seconds);
    while (left > 0) {
        left = sleep(left);
    }
}

bool ConsoleTimer::waitForTerminalKey(int seconds) {
    if (!inputClosed_) {
        fd_set input;
        FD_ZERO(&input);
        FD_SET(STDIN_FILENO, &input);
        timeval timeout;
        timeout.tv_sec = seconds;
        timeout.tv_usec = 0;

        // Terminal satır satır okur: kullanıcı Enter'a basınca stdin okunabilir olur
        int ready = select(STDIN_FILENO + 1, &input, NULL, NULL, &timeout);
        if (ready <= 0) {
            return false;   // süre doldu
        }

        // Satırı tüket, menü onu komut sanmasın
        std::string line;
        if (std::getline(std::cin, line)) {
            return true;
        }
        // EOF (Ctrl+D): select hemen döndü, süre beklenmedi. Aşağıda beklenir.
        inputClosed_ = true;
    }
    wait(seconds);
    return false;
}

#endif

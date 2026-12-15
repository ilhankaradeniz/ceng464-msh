#ifndef MSH_CONSOLE_TIMER_H
#define MSH_CONSOLE_TIMER_H

#include "Timer.h"

// Gerçek saatle bekleyen ve klavyeyi (std::cin) yoklayan Timer.
// Linux/macOS'ta select(), Windows'ta _kbhit() kullanır.
// Giriş dosyadan ya da pipe'tan geliyorsa ("msh < senaryo.txt") sıradaki boş satır
// Enter'a basmak sayılır; böylece senaryo yazılı girişle de denenebilir.
class ConsoleTimer : public Timer {
public:
    ConsoleTimer();
    virtual ~ConsoleTimer();

    virtual void wait(int seconds);
    virtual bool waitForKey(int seconds);

private:
    ConsoleTimer(const ConsoleTimer&);
    ConsoleTimer& operator=(const ConsoleTimer&);

    // Klavyeden gelen girişte en fazla seconds bekler, Enter'a basılırsa true.
    bool waitForTerminalKey(int seconds);

    // Girdi bittiyse (EOF, örneğin dosyadan yönlendirilmiş girdi) artık tuşa
    // basılamaz: waitForKey() süreyi bekleyip false döner.
    bool inputClosed_;
};

#endif

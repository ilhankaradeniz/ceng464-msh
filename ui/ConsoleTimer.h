#ifndef MSH_CONSOLE_TIMER_H
#define MSH_CONSOLE_TIMER_H

#include "Timer.h"

// Gerçek saatle bekleyen ve klavyeyi (std::cin) yoklayan Timer.
// Linux/macOS'ta select(), Windows'ta _kbhit() kullanır.
class ConsoleTimer : public Timer {
public:
    ConsoleTimer();
    virtual ~ConsoleTimer();

    virtual void wait(int seconds);
    virtual bool waitForKey(int seconds);

private:
    ConsoleTimer(const ConsoleTimer&);
    ConsoleTimer& operator=(const ConsoleTimer&);

    // Girdi bittiyse (EOF, örneğin dosyadan yönlendirilmiş girdi) artık tuşa
    // basılamaz: waitForKey() süreyi bekleyip false döner.
    bool inputClosed_;
};

#endif

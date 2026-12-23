#ifndef MSH_TIMER_H
#define MSH_TIMER_H

// Zamanlayıcı ve kesme mekanizması (Dev 3). Güvenlik ve algılama akışları
// beklemeleri bunun üzerinden yapar. C++98'de std::thread olmadığı için
// "süre dolmadan tuşa basılırsa dur" davranışı beklerken klavyeyi yoklayarak yapılır.
// Gerçek program ConsoleTimer kullanır, testler beklemeden çalışan sahte bir Timer verir.
class Timer {
public:
    virtual ~Timer() {}

    // seconds saniye bekler. Kullanıcı kesemez (güvenlik akışı, REQ13).
    virtual void wait(int seconds) = 0;

    // En fazla seconds saniye bekler. Kullanıcı bu sürede Enter'a basarsa
    // beklemeyi bırakır ve true döner. Süre dolarsa false döner (REQ14-16).
    virtual bool waitForKey(int seconds) = 0;
};

#endif

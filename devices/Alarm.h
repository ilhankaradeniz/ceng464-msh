#ifndef MSH_ALARM_H
#define MSH_ALARM_H

#include <string>

// Evdeki tek alarm. Singleton, kapatılamaz (REQ6). Dev 1 uygular.
// Device'tan türemez ve DeviceManager'a eklenmez.
class Alarm {
public:
    static Alarm& getInstance();

    void activate();      // alarm çalmaya başlar, ekrana mesaj yazar
    void deactivate();    // kullanıcı onayladı (senaryo adım 25)
    bool isRinging() const;

    // Status ekranında görünen satır
    std::string getInfo() const;

private:
    Alarm();
    ~Alarm();
    Alarm(const Alarm&);
    Alarm& operator=(const Alarm&);

    bool ringing_;
};

#endif

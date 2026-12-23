#ifndef MSH_ALARM_H
#define MSH_ALARM_H

#include <iosfwd>
#include <string>

// Evdeki tek alarm. Singleton, kapatılamaz (REQ6). Dev 1 uygular.
// Device'tan türemez ve DeviceManager'a eklenmez.
class Alarm {
public:
    static Alarm& getInstance();

    void activate();      // alarm çalmaya başlar, ekrana mesaj yazar
    void deactivate();    // onay (adım 25) ya da 5 sn zaman aşımı (adım 26)
    bool isRinging() const;

    // Marka ve model (ödev 2.4): "Bosch AMAX 2100"
    std::string getName() const;

    // Status ekranında görünen satır
    std::string getInfo() const;

    // Mesajların yazılacağı akış. Varsayılan std::cout; testler ostringstream verir.
    void setOutput(std::ostream& out);

private:
    Alarm();
    ~Alarm();
    Alarm(const Alarm&);
    Alarm& operator=(const Alarm&);

    bool ringing_;
    std::ostream* out_;
};

#endif

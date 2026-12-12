#ifndef MSH_CHINA_LIGHT_H
#define MSH_CHINA_LIGHT_H

#include <string>

// (Adapter pattern) Device arayüzünü bilmez switchOn/switchOff ve 0-255 arası parlaklık seviyesi kullanır
class ChinaLight {
public:
    ChinaLight();

    void switchOn();
    void switchOff();
    bool isSwitchedOn() const;

    void setLevel(int level);    // 0-255 arası, dışına taşarsa sınırlanır
    int getLevel() const;

    std::string getConnectorType() const;
    std::string getBrandModel() const;   // marka ve model (ödev 2.4)

private:
    bool switchedOn_;
    int level_;
};

#endif
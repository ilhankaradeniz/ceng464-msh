#ifndef MSH_TV_H
#define MSH_TV_H

#include <string>
#include "Device.h"

// TV base class. Model (Samsung/LG) adım 9, 11 ve 14'te kullanıcıdan alınır;
// UI seçilen modele göre SamsungTVFactory ya da LGTVFactory'yi çağırır.
// Device::getName() marka ve modeli döndürür (ödev 2.4): "Samsung QE55Q60C", "LG 55UR78006".
class TV : public Device {
public:
    virtual ~TV();

protected:
    explicit TV(const std::string& name);

    // Prototype yardımcısı: kopyanın id, güç ve observer durumunu sıfırlar.
    void resetCopyState();
};

class SamsungTV : public TV {
public:
    SamsungTV();
    virtual ~SamsungTV();

    virtual Device* clone() const;
    virtual std::string getInfo() const;
};

class LGTV : public TV {
public:
    LGTV();
    virtual ~LGTV();

    virtual Device* clone() const;
    virtual std::string getInfo() const;
};

#endif
#ifndef MSH_LIGHT_H
#define MSH_LIGHT_H

#include <iosfwd>
#include <string>
#include "Device.h"

// Işık base class. Marka alt sınıfları: PhilipsLight, OsramLight (ödev 2.4).
// Device::getName() marka ve modeli döndürür: "Philips Hue White A60".
// Ayarlar (adım 5): label (kullanıcının verdiği ad, ör. Chandelier), color,
// illum (parlaklık, yüzde olarak 0-100). Prototype ile kopyalanır (adım 6).
class Light : public Device {
public:
    virtual ~Light();

    const std::string& getLabel() const;
    const std::string& getColor() const;
    int getIllum() const;

    // Adım 5: name, color, illum değerlerini sorar. Boş satır = köşeli parantezdeki değer.
    // Sorulan "name" kullanıcının verdiği addır (label); marka-model değişmez.
    // illum 0-100 dışındaysa tekrar sorar. Giriş biterse (EOF) mevcut değerler kalır.
    virtual void configure(std::istream& in, std::ostream& out);

    // Sadece cihaza özel ayarlar: "Chandelier, White, 80%".
    // "Light 2: on INACTIVE" kısmını Dev 2 basıyor, burada tekrarlanmaz.
    virtual std::string getInfo() const;

protected:
    Light(const std::string& brandModel, const std::string& label,
          const std::string& color, int illum);

    // Prototype yardımcısı: kopyanın id, güç ve observer durumunu sıfırlar.
    void resetCopyState();

private:
    std::string label_;
    std::string color_;
    int illum_;
};

class PhilipsLight : public Light {
public:
    PhilipsLight(const std::string& label, const std::string& color, int illum);
    virtual ~PhilipsLight();
    virtual Device* clone() const;
};

class OsramLight : public Light {
public:
    OsramLight(const std::string& label, const std::string& color, int illum);
    virtual ~OsramLight();
    virtual Device* clone() const;
};

#endif

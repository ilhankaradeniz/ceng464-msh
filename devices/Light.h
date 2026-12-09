#ifndef MSH_LIGHT_H
#define MSH_LIGHT_H

#include <string>
#include "Device.h"

// Işık cihazı (REQ10: Prototype ile kopyalanabilir).
// Ayarlar: name, color, illum (parlaklık, yüzde olarak 0-100).
class Light : public Device {
public:
    Light(const std::string& name, const std::string& color, int illum);
    virtual ~Light();

    const std::string& getColor() const;
    int getIllum() const;

    // Prototype: config'i aynı, id'si ve observer'ları temiz yeni bir ışık döndürür.
    // Sahipliği çağırana geçer (senaryo adım 6: Light 1 -> Light 2..10).
    virtual Device* clone() const;

    // Sadece cihaza özel ayarlar: "Chandelier, White, 80%".
    // "Light 2: on INACTIVE" kısmını Dev 2 basıyor, burada tekrarlanmaz.
    virtual std::string getInfo() const;

private:
    std::string color_;
    int illum_;
};

#endif
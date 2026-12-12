#ifndef MSH_CHINA_LIGHT_ADAPTER_H
#define MSH_CHINA_LIGHT_ADAPTER_H

#include <string>
#include "Light.h"
#include "ChinaLight.h"

// Adapter pattern: ADAPTER. ChinaLight'ı Light ve Device arayüzüne uyarlar
// Sistem bunu normal bir ışık gibi kullanır (DEV_LIGHT, Light 11), açma/kapama ve parlaklık çağrıları ChinaLight'ın kendi arayüzüne çevrilir
class ChinaLightAdapter : public Light {
public:
    // Marka-model (getName) adaptee'den gelir: ChinaLight::getBrandModel()
    ChinaLightAdapter(const std::string& label, const std::string& color, int illum);
    virtual ~ChinaLightAdapter();

    virtual bool powerOn();
    virtual bool powerOff();

    virtual Device* clone() const;
    virtual void configure(std::istream& in, std::ostream& out);

    //"Chandelier, White, 80%, China connector".
    virtual std::string getInfo() const;

    const ChinaLight& getConnector() const;

private:
    static int percentToLevel(int percent);
    void syncLevel();

    ChinaLight light_;
};

#endif
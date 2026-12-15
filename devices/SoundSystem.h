#ifndef MSH_SOUND_SYSTEM_H
#define MSH_SOUND_SYSTEM_H

#include <string>
#include "Device.h"

// Müzik sistemi (senaryoda "Music System", adı marka ve model: "Sony MHC-V13").
// Açılışta SmartHome (Dev 2) bir tane
// ekler, Party modunda açılır, Evening modunda kapanır. Kritik cihaz değildir.
class SoundSystem : public Device {
public:
    SoundSystem();
    virtual ~SoundSystem();

    int getVolume() const;

    virtual Device* clone() const;

    // Sadece cihaza özel ayar: "Volume: 50%".
    virtual std::string getInfo() const;

private:
    int volume_;
};

#endif
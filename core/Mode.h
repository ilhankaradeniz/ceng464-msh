#ifndef MSH_MODE_H
#define MSH_MODE_H

#include <string>
#include "SmartHome.h"      // ModeType enum'ı
#include "DeviceManager.h"

// Strategy pattern: her mod, hangi cihaz türünün açık olacağına kendisi karar verir.
class Mode {
public:
    virtual ~Mode() {}
    virtual ModeType getType() const = 0;
    virtual std::string getName() const = 0;

    // Bütün cihazlara bu modu uygular (mod değiştiğinde)
    void apply(DeviceManager& devices) const;

    // Tek bir cihaza uygular (yeni cihaz eklendiğinde)
    void applyTo(Device& device) const;

protected:
    // Her modun değişen kısmı: bu tür açık mı olmalı?
    virtual bool isOnFor(DeviceType type) const = 0;
};

class NormalMode : public Mode {
public:
    virtual ModeType getType() const { return MODE_NORMAL; }
    virtual std::string getName() const { return "Normal"; }
protected:
    virtual bool isOnFor(DeviceType type) const;
};

class EveningMode : public Mode {
public:
    virtual ModeType getType() const { return MODE_EVENING; }
    virtual std::string getName() const { return "Evening"; }
protected:
    virtual bool isOnFor(DeviceType type) const;
};

class PartyMode : public Mode {
public:
    virtual ModeType getType() const { return MODE_PARTY; }
    virtual std::string getName() const { return "Party"; }
protected:
    virtual bool isOnFor(DeviceType type) const;
};

class CinemaMode : public Mode {
public:
    virtual ModeType getType() const { return MODE_CINEMA; }
    virtual std::string getName() const { return "Cinema"; }
protected:
    virtual bool isOnFor(DeviceType type) const;
};

// Enum'dan doğru mod nesnesini oluşturur. Sahiplik çağırana geçer.
Mode* createMode(ModeType type);

#endif
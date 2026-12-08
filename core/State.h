#ifndef MSH_STATE_H
#define MSH_STATE_H

#include <string>
#include "SmartHome.h"   // StateType enum'ı burada tanımlı

// State pattern: sistemin her state'i kendi sınıfı.
class SystemState { // virtual sinif dogrudan nesne olusturulamaz sadece turetilir.
public:
    virtual ~SystemState() {} // destructuor da virtual cunku delete dedigimizde gercek turun destructor'inin cagirilmasi lazim
    virtual StateType getType() const = 0;
    virtual std::string getName() const = 0;
};

class NormalState : public SystemState {
public:
    virtual StateType getType() const { return STATE_NORMAL; }
    virtual std::string getName() const { return "Normal"; }
};

class HighPerformanceState : public SystemState {
public:
    virtual StateType getType() const { return STATE_HIGH_PERFORMANCE; }
    virtual std::string getName() const { return "High Performance"; }
};

class LowPowerState : public SystemState {
public:
    virtual StateType getType() const { return STATE_LOW_POWER; }
    virtual std::string getName() const { return "Low Power"; }
};

class SleepState : public SystemState {
public:
    virtual StateType getType() const { return STATE_SLEEP; }
    virtual std::string getName() const { return "Sleep"; }
};

// Enum'dan doğru state nesnesini oluşturur. Sahiplik çağırana geçer.
SystemState* createState(StateType type);

#endif
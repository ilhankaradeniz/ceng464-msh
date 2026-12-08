#ifndef MSH_SMART_HOME_H
#define MSH_SMART_HOME_H

#include <string>
#include <vector>
#include "Device.h"
#include "DeviceManager.h"

enum ModeType { MODE_NORMAL, MODE_EVENING, MODE_PARTY, MODE_CINEMA };
enum StateType { STATE_NORMAL, STATE_HIGH_PERFORMANCE, STATE_LOW_POWER, STATE_SLEEP };
enum NotificationType { NOTIFY_LOG, NOTIFY_ALARM, NOTIFY_SMS };
enum PowerResult { POWER_OK, POWER_NOT_FOUND, POWER_CRITICAL, POWER_INACTIVE};

// Dev 2'nin iç sınıfları. Adlarını ve tasarımlarını Dev 2 belirler.
class Mode;            // Strategy: mode'lar
class StateHistory;    // State + Memento: state'ler ve geçmiş listesi
class FailureNotifier; // DeviceObserver'ı uygular, Strategy: Log/Alarm/SMS

// Facade: menü (ui) sistemle sadece bu sınıf üzerinden konuşur (Dev 2 uygular).
class SmartHome {
public:
    // Açılış: Mode Normal, State Normal, bildirim türü Log.
    // Sound System burada oluşturulup eklenir (senaryo adım 4: "Music System off").
    // Alarm singleton'dır ve DeviceManager'a EKLENMEZ.
    SmartHome();
    ~SmartHome();

    // [1] Get Home Status: mode, state ve tüm cihazların listesi.
    std::string getHomeStatus() const;

    // [2] Add Device. Cihazı ui factory ile oluşturur, sahipliği SmartHome'a geçer.
    // O anki mode'un ayarı yeni cihaza uygulanır (Normal modda ışık açık başlar).
    // Verilen id'yi döndürür.
    int addDevice(Device* device);

    // [3] Remove Device. Listeleme için getDevices() kullanılır.
    bool removeDevice(DeviceType type, int id);
    std::vector<Device*> getDevices(DeviceType type) const;

    // [4] [5] Power on / off
    PowerResult powerOn(DeviceType type, int id);
    PowerResult powerOff(DeviceType type, int id);

    // [6] Change Mode
    void setMode(ModeType mode);
    std::string getModeName() const;

    // [7] Change State. Eski state geçmiş listesine eklenir (REQ11).
    void setState(StateType state);
    bool previousState();   // geri gidilecek state yoksa false (REQ12)
    bool nextState();       // ileri gidilecek state yoksa false (REQ12)
    std::string getStateName() const;

    // Arıza bildirim türü (REQ9)
    void setNotificationType(NotificationType type);

    // Simulate Event: cihazı bozar, bildirim observer üzerinden gider (adım 27).
    bool simulateFailure(DeviceType type, int id);

private:
    SmartHome(const SmartHome&);
    SmartHome& operator=(const SmartHome&);

    DeviceManager devices_;
    Mode* mode_;
    StateHistory* states_;
    FailureNotifier* notifier_;
};

#endif

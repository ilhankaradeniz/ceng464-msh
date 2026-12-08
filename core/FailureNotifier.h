#ifndef MSH_FAILURE_NOTIFIER_H
#define MSH_FAILURE_NOTIFIER_H

#include <ostream>
#include "Device.h"
#include "SmartHome.h"   // NotificationType enum'ı

// ---------------------------------------------------------------------------
// Strategy: arıza bildirimi nasıl yapılacak (REQ9)
// ---------------------------------------------------------------------------
class NotificationStrategy {
public:
    virtual ~NotificationStrategy() {}
    virtual NotificationType getType() const = 0;
    virtual void notify(const Device& device, std::ostream& out) const = 0;
};

class LogNotification : public NotificationStrategy {
public:
    virtual NotificationType getType() const { return NOTIFY_LOG; }
    virtual void notify(const Device& device, std::ostream& out) const;
};

class AlarmNotification : public NotificationStrategy {
public:
    virtual NotificationType getType() const { return NOTIFY_ALARM; }
    virtual void notify(const Device& device, std::ostream& out) const;
};

class SmsNotification : public NotificationStrategy {
public:
    virtual NotificationType getType() const { return NOTIFY_SMS; }
    virtual void notify(const Device& device, std::ostream& out) const;
};

// Enum'dan doğru stratejiyi oluşturur. Sahiplik çağırana geçer.
NotificationStrategy* createNotification(NotificationType type);

// ---------------------------------------------------------------------------
// Observer: cihaz bozulunca haber alır, seçili stratejiyi çalıştırır
// ---------------------------------------------------------------------------
class FailureNotifier : public DeviceObserver {
public:
    // Mesajların yazılacağı yer: SmartHome cout verir, testler ostringstream.
    explicit FailureNotifier(std::ostream& out);
    virtual ~FailureNotifier();

    void setType(NotificationType type);
    NotificationType getType() const;

    // DeviceObserver arayüzü: Device::setInactive() bunu çağırır
    virtual void onDeviceFailure(Device& device);

private:
    FailureNotifier(const FailureNotifier&);
    FailureNotifier& operator=(const FailureNotifier&);

    std::ostream& out_;
    NotificationStrategy* strategy_;
};

#endif
#include "FailureNotifier.h"
#include "DeviceLabel.h"
#include "Logger.h"

using namespace std;

// ---------------------------------------------------------------------------
// Stratejiler: her biri ekrana bir mesaj basar (belge 2.4)
// ---------------------------------------------------------------------------
void LogNotification::notify(const Device& device, ostream& out) const {
    string message = deviceLabel(device) + " failure";
    Logger::getInstance().log(message);
    out << "A log message is written (" << message << ")." << endl;
}

void AlarmNotification::notify(const Device& device, ostream& out) const {
    out << "The alarm is activated (" << deviceLabel(device) << " failure)." << endl;
}

void SmsNotification::notify(const Device& device, ostream& out) const {
    out << "A SMS is sent (" << deviceLabel(device) << " failure)." << endl;
}

NotificationStrategy* createNotification(NotificationType type) {
    switch (type) {
    case NOTIFY_LOG:   return new LogNotification();
    case NOTIFY_ALARM: return new AlarmNotification();
    case NOTIFY_SMS:   return new SmsNotification();
    }
    return new LogNotification();
}

// ---------------------------------------------------------------------------
// Observer
// ---------------------------------------------------------------------------
FailureNotifier::FailureNotifier(ostream& out)
    : out_(out), strategy_(createNotification(NOTIFY_LOG)) {}

FailureNotifier::~FailureNotifier() {
    delete strategy_;
}

void FailureNotifier::setType(NotificationType type) {
    NotificationStrategy* strategy = createNotification(type);
    delete strategy_;
    strategy_ = strategy;
}

NotificationType FailureNotifier::getType() const {
    return strategy_->getType();
}

void FailureNotifier::onDeviceFailure(Device& device) {
    strategy_->notify(device, out_);
}
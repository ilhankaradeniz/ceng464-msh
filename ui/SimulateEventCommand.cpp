// SimulateEventCommand: sensör olaylarını ve cihaz arızasını menüden tetikler (Dev 3).
#include <ostream>
#include "Camera.h"
#include "Detector.h"
#include "Prompt.h"
#include "SimulateEventCommand.h"
#include "SmartHome.h"

SimulateEventCommand::SimulateEventCommand(SmartHome& home, Prompt& prompt)
    : MenuCommand(home, prompt) {}

std::string SimulateEventCommand::getTitle() const { return "Simulate Event"; }

std::string SimulateEventCommand::execute() {
    char c = 0;
    if (!prompt().askLetter("Event: (M)otion, (S)moke, (G)as, device (F)ailure: ", "MSGF", 0, c)) {
        return "Simulate Event cancelled";
    }
    switch (c) {
    case 'M': return motion();
    case 'S': return detection(true);
    case 'G': return detection(false);
    default:  return failure();
    }
}

std::string SimulateEventCommand::motion() {
    int id = 0;
    if (!askId(DEV_CAMERA, id)) {
        return "Simulate Event cancelled";
    }
    Camera* camera = dynamic_cast<Camera*>(findDevice(DEV_CAMERA, id));
    std::string name = label(DEV_CAMERA, id);
    if (camera == NULL) {
        out() << name << " not found." << std::endl;
        return name + " not found";
    }
    // Güvenlik sistemi kamera açıkken çalışır: kapalı, bozuk ya da motion detection
    // OFF kamera algılamaz (LLR-DEV-22)
    if (!camera->detectMotion()) {
        out() << name << " did not detect motion (it is off, INACTIVE or its motion"
                         " detection is off)." << std::endl;
        return name + " did not detect motion";
    }
    return "Motion detected by " + name;
}

std::string SimulateEventCommand::detection(bool smoke) {
    int id = 0;
    if (!askId(DEV_DETECTOR, id)) {
        return "Simulate Event cancelled";
    }
    SmokeGasDetector* detector = dynamic_cast<SmokeGasDetector*>(findDevice(DEV_DETECTOR, id));
    std::string name = label(DEV_DETECTOR, id);
    std::string what = smoke ? "Smoke" : "Gas";
    if (detector == NULL) {
        out() << name << " not found." << std::endl;
        return name + " not found";
    }
    bool detected = smoke ? detector->detectSmoke() : detector->detectGas();
    if (!detected) {
        out() << name << " is INACTIVE and did not detect anything." << std::endl;
        return name + " did not detect " + (smoke ? "smoke" : "gas");
    }
    return what + " detected by " + name;
}

std::string SimulateEventCommand::failure() {
    DeviceType type = DEV_LIGHT;
    int id = 0;
    if (!prompt().askDeviceType(type) || !askId(type, id)) {
        return "Simulate Event cancelled";
    }
    std::string name = label(type, id);
    Device* device = findDevice(type, id);
    if (device == NULL) {
        out() << name << " not found." << std::endl;
        return name + " not found";
    }
    if (!device->isActive()) {
        out() << name << " is already INACTIVE." << std::endl;
        return name + " is already INACTIVE";
    }

    // REQ9: kullanıcı bildirim türünü seçer (LLR-UI-11)
    char c = 0;
    if (!prompt().askLetter("Notify by: (L)og, (A)larm, (S)MS [L]: ", "LAS", 'L', c)) {
        return "Simulate Event cancelled";
    }
    std::string by = (c == 'L') ? "Log" : (c == 'A') ? "Alarm" : "SMS";
    home().setNotificationType(c == 'L' ? NOTIFY_LOG : c == 'A' ? NOTIFY_ALARM : NOTIFY_SMS);

    // Cihaz bozulur, bildirimi core'daki observer yazar ("A SMS is sent (Light 2 failure).")
    home().simulateFailure(type, id);
    out() << name << " is now INACTIVE." << std::endl;
    return name + " failure, notified by " + by;
}

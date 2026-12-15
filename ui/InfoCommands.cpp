// Bilgi ekranları ve çıkış: Status, Manual, About, Shutdown (Command pattern, Dev 3).
#include <ostream>
#include "InfoCommands.h"
#include "SmartHome.h"

// [1] Get Home Status ------------------------------------------------------

ShowStatusCommand::ShowStatusCommand(SmartHome& home, Prompt& prompt)
    : MenuCommand(home, prompt) {}

std::string ShowStatusCommand::getTitle() const { return "Get Home Status"; }

std::string ShowStatusCommand::execute() {
    out() << home().getHomeStatus();
    return "Get Home Status";
}

// [8] Manual ----------------------------------------------------------------

ManualCommand::ManualCommand(SmartHome& home, Prompt& prompt) : MenuCommand(home, prompt) {}

std::string ManualCommand::getTitle() const { return "Manual"; }

std::string ManualCommand::execute() {
    out() << "MSH MANUAL\n"
             "Type the number of a menu item and press Enter.\n"
             "\n"
             "[1]  Get Home Status   Shows the mode, the state and every device\n"
             "                       (on/off, INACTIVE when the device has failed).\n"
             "[2]  Add Device        Asks for the device type and the quantity.\n"
             "                       Types: (L)ight, (D)etector (smoke and gas), (C)amera,\n"
             "                       (T)V, (S)ound System. When you add more than one device,\n"
             "                       MSH can copy the first device's configuration to the others.\n"
             "[3]  Remove Device     Lists the devices of a type and removes the one you choose.\n"
             "[4]  Power On Device   An INACTIVE (failed) device cannot be powered on.\n"
             "[5]  Power Off Device  The detector and the alarm cannot be powered off.\n"
             "[6]  Change Mode       Normal, Evening, Party or Cinema. Cameras and the detector\n"
             "                       stay on in every mode.\n"
             "[7]  Change State      Normal, High Performance, Low Power or Sleep, or go back\n"
             "                       and forward in the list of earlier states.\n"
             "[8]  Manual            Shows this text.\n"
             "[9]  About             Product and developer information.\n"
             "[10] Shutdown          Closes the log file and exits.\n"
             "[0]  Simulate Event    Motion, smoke or gas detection, or a device failure.\n"
             "\n"
             "Security: when a camera detects motion, the alarm rings for 5 seconds, all lights\n"
             "turn on for 5 seconds and the police is called.\n"
             "Detection: when smoke or gas is detected, the alarm rings for 10 seconds. Press\n"
             "Enter to acknowledge it. If nobody does, the lights blink and the fire station is\n"
             "called. Every menu operation is written to the log file msh.log."
          << std::endl;
    return "Manual";
}

// [9] About -----------------------------------------------------------------

AboutCommand::AboutCommand(SmartHome& home, Prompt& prompt) : MenuCommand(home, prompt) {}

std::string AboutCommand::getTitle() const { return "About"; }

std::string AboutCommand::execute() {
    out() << "MY SWEET HOME (MSH) 1.0\n"
             "A menu-driven smart home control panel.\n"
             "CENG-464 Design Patterns with C++ term project.\n"
             "\n"
             "Developers:\n"
             "  Gokce Hilal Buyuk   Developer 1: devices\n"
             "  Emre Agan           Developer 2: core\n"
             "  Ibrahim Tugrul      Developer 3: menu, security and detection flows\n"
             "  Ilhan Karadeniz     Integrator: build, integration, logger, report"
          << std::endl;
    return "About";
}

// [10] Shutdown -------------------------------------------------------------

ShutdownCommand::ShutdownCommand(SmartHome& home, Prompt& prompt) : MenuCommand(home, prompt) {}

std::string ShutdownCommand::getTitle() const { return "Shutdown"; }

std::string ShutdownCommand::execute() {
    out() << "MSH is shutting down. Goodbye." << std::endl;
    return "Shutdown";
}

bool ShutdownCommand::isExit() const { return true; }

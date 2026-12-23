// Prompt: menü komutlarının ortak klavye girişi (Dev 3).
#include <cctype>
#include <cstdlib>
#include <istream>
#include <ostream>
#include "Prompt.h"

Prompt::Prompt(std::istream& in, std::ostream& out) : in_(in), out_(out) {}

std::istream& Prompt::in() { return in_; }
std::ostream& Prompt::out() { return out_; }

bool Prompt::isClosed() const {
    return !in_.good();
}

bool Prompt::readLine(std::string& line) {
    if (!std::getline(in_, line)) {
        return false;
    }
    // Windows'ta yönlendirilmiş girişte satır sonunda '\r' kalabilir
    std::string::size_type first = line.find_first_not_of(" \t\r");
    std::string::size_type last = line.find_last_not_of(" \t\r");
    line = (first == std::string::npos) ? "" : line.substr(first, last - first + 1);
    return true;
}

bool Prompt::askLetter(const std::string& question, const std::string& keys, char def,
                       char& choice) {
    out_ << question;
    std::string line;
    if (!readLine(line)) {
        return false;
    }
    if (line.empty() && def != 0) {
        choice = def;
        return true;
    }
    if (line.size() == 1) {
        char c = static_cast<char>(std::toupper(static_cast<unsigned char>(line[0])));
        if (keys.find(c) != std::string::npos) {
            choice = c;
            return true;
        }
    }
    out_ << "Invalid choice." << std::endl;
    return false;
}

bool Prompt::askNumber(const std::string& question, int min, int max, int def, int& value) {
    out_ << question;
    std::string line;
    if (!readLine(line)) {
        return false;
    }
    if (line.empty() && def >= min) {
        value = def;
        return true;
    }
    char* end = NULL;
    long n = std::strtol(line.c_str(), &end, 10);
    if (!line.empty() && *end == '\0' && n >= min && n <= max) {
        value = static_cast<int>(n);
        return true;
    }
    out_ << "Invalid number. Enter a number between " << min << " and " << max << "." << std::endl;
    return false;
}

bool Prompt::askYesNo(const std::string& question, bool def, bool& value) {
    char c = 0;
    if (!askLetter(question, "YN", def ? 'Y' : 'N', c)) {
        return false;
    }
    value = (c == 'Y');
    return true;
}

bool Prompt::askDeviceType(DeviceType& type) {
    char c = 0;
    if (!askLetter("Device type: (L)ight, (D)etector, (C)amera, (T)V, (S)ound System: ",
                   "LDCTS", 0, c)) {
        return false;
    }
    switch (c) {
    case 'L': type = DEV_LIGHT;    break;
    case 'D': type = DEV_DETECTOR; break;
    case 'C': type = DEV_CAMERA;   break;
    case 'T': type = DEV_TV;       break;
    default:  type = DEV_SOUND;    break;
    }
    return true;
}

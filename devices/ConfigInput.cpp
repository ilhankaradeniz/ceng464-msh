#include <iostream>
#include "ConfigInput.h"

bool askText(std::istream& in, std::ostream& out, const std::string& label,
             const std::string& def, std::string& result) {
    out << label << " [" << def << "]: ";
    std::string line;
    if (!std::getline(in, line)) {
        return false;
    }
    result = line.empty() ? def : line;
    return true;
}

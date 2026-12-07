// GEÇİCİ İSKELET: Developer 3 bu dosyanın içini dolduracak.
#include "Logger.h"

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() {}
Logger::~Logger() {}

bool Logger::open(const std::string& /*fileName*/) { return true; }
void Logger::close() {}
bool Logger::isOpen() const { return false; }
void Logger::log(const std::string& /*message*/) {}

// Logger: menü işlemlerini dosyaya yazar (REQ4). Singleton. Integrator.
#include <ctime>
#include "Logger.h"

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

Logger::Logger() {}
Logger::~Logger() {
    close();
}

bool Logger::open(const std::string& fileName) {                
    if (file_.is_open()) {
        file_.close();
    }

    // C++98 de open() eski hata bayrraklarini temizlemez: elle temizle
    file_.clear();
    // trunc: her çalıştırma yeni bir log ile başlar (senaryo adım 1: "Log file is created")
    file_.open(fileName.c_str(), std::ios::out | std::ios::trunc);
    return file_.is_open();
}

void Logger::close() {
    // Zaten kapalı bir akışı kapatmak failbit'i açar: önce kontrol et
    if (file_.is_open()) {
        file_.close();
    }
}

bool Logger::isOpen() const {                    
    return file_.is_open();
}

void Logger::log(const std::string& message) {
    
    if(!file_.is_open()){
        return;
    }

    char stamp[20]; // Zaman damgası: ... 19 karakter + '\0'
    std::time_t now = std::time(NULL);
    const std::tm* local = std::localtime(&now);
    
    if(local == NULL || std::strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", local) == 0){
        stamp[0] = '\0';
    }

    file_ << "[" << stamp << "] " << message << std::endl; // endl: satırı hemen diske yazar

}

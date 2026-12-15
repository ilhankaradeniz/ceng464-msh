// common modülünün testleri: Logger (integrator).
// Hata varsa program 1 döndürür, böylece CI testi kırmızıya çevirir.
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "Logger.h"

static int g_checks = 0;
static int g_failures = 0;

#define CHECK(cond)                                                          \
    do {                                                                     \
        ++g_checks;                                                          \
        if (!(cond)) {                                                       \
            ++g_failures;                                                    \
            std::cout << "  HATA satir " << __LINE__ << ": " #cond << std::endl; \
        }                                                                    \
    } while (0)

static const char* kFile = "common_test.log";

// Dosyanın bütün satırlarını okur (dosya yoksa boş liste)
static std::vector<std::string> readLines() {
    std::vector<std::string> lines;
    std::ifstream in(kFile);
    std::string line;
    while (std::getline(in, line)) {
        lines.push_back(line);
    }
    return lines;
}

// "[2026-12-15 13:52:14] mesaj" biçiminde mi?
static bool isLogLine(const std::string& line, const std::string& message) {
    return line.size() == 22 + message.size()
        && line[0] == '[' && line[20] == ']' && line[21] == ' '
        && line.substr(22) == message;
}

static void testOpenCreatesFile() {
    std::cout << "[common] open() dosyayi olusturur (LLR-COM-01)" << std::endl;
    Logger& logger = Logger::getInstance();
    std::remove(kFile);

    CHECK(logger.open(kFile));
    CHECK(logger.isOpen());
    std::ifstream in(kFile);
    CHECK(in.is_open());          // dosya diskte var

    logger.close();
}

static void testLogWritesLines() {
    std::cout << "[common] log() zaman damgali satir yazar (LLR-COM-02)" << std::endl;
    Logger& logger = Logger::getInstance();
    logger.open(kFile);
    logger.log("MSH started");
    logger.log("Menu 2: Light 1..10 added");

    // Dosya hâlâ açıkken okunur: endl satırı hemen diske yazmış olmalı
    std::vector<std::string> lines = readLines();
    CHECK(lines.size() == 2);
    if (lines.size() == 2) {
        CHECK(isLogLine(lines[0], "MSH started"));
        CHECK(isLogLine(lines[1], "Menu 2: Light 1..10 added"));
    }

    logger.close();
}

static void testOpenTruncates() {
    std::cout << "[common] her open() yeni bir log baslatir (trunc)" << std::endl;
    Logger& logger = Logger::getInstance();
    logger.open(kFile);
    logger.log("first run");
    logger.close();

    logger.open(kFile);
    logger.log("second run");
    logger.close();

    std::vector<std::string> lines = readLines();
    CHECK(lines.size() == 1);
    if (lines.size() == 1) {
        CHECK(isLogLine(lines[0], "second run"));
    }
}

static void testCloseStopsLogging() {
    std::cout << "[common] close() sonrasi log() hicbir sey yazmaz (LLR-COM-03)" << std::endl;
    Logger& logger = Logger::getInstance();
    logger.open(kFile);
    logger.log("before close");
    logger.close();
    CHECK(!logger.isOpen());

    logger.log("after close");     // sessizce yok sayılmalı
    logger.close();                // iki kez kapatmak zararsız olmalı

    std::vector<std::string> lines = readLines();
    CHECK(lines.size() == 1);
}

static void testReopenAfterFailure() {
    std::cout << "[common] acilamayan dosyadan sonra tekrar acilabilir (clear)" << std::endl;
    Logger& logger = Logger::getInstance();

    CHECK(!logger.open("/klasor/yok/msh.log"));   // klasör yok: açılamaz
    CHECK(!logger.isOpen());

    CHECK(logger.open(kFile));                    // failbit temizlenmiş olmalı
    logger.log("after failure");
    std::vector<std::string> lines = readLines();
    CHECK(lines.size() == 1);
    if (lines.size() == 1) {
        CHECK(isLogLine(lines[0], "after failure"));
    }

    logger.close();
}

int main() {
    testOpenCreatesFile();
    testLogWritesLines();
    testOpenTruncates();
    testCloseStopsLogging();
    testReopenAfterFailure();
    std::remove(kFile);

    std::cout << (g_checks - g_failures) << "/" << g_checks << " kontrol gecti" << std::endl;
    return g_failures == 0 ? 0 : 1;
}

#ifndef MSH_LOGGER_H
#define MSH_LOGGER_H

#include <fstream>
#include <string>

// Menü işlemlerini dosyaya yazar (REQ4). Singleton (Dev 3 uygular).
// Dosya açılışta open() ile oluşturulur, kapanışta close() ile kapatılır.
class Logger {
public:
    // Tek Logger nesnesine erişim noktası.
    static Logger& getInstance();

    // main() başında bir kez çağrılır. Dosya açılamazsa false döner.
    bool open(const std::string& fileName);

    // Shutdown (menü 10) sırasında çağrılır.
    void close();
    bool isOpen() const;

    // Bir satır yazar: "[zaman] mesaj". Dosya açık değilse hiçbir şey yapmaz.
    void log(const std::string& message);

private:
    // Dışarıdan oluşturma, silme ve kopyalama yasak: tek nesne olsun.
    Logger();
    ~Logger();
    Logger(const Logger&);
    Logger& operator=(const Logger&);

    std::ofstream file_;
};

#endif

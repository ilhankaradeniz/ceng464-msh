#ifndef MSH_PROMPT_H
#define MSH_PROMPT_H

#include <iosfwd>
#include <string>
#include "Device.h"

// Menü komutlarının ortak klavye girişi (REQ3, Dev 3).
// Her soru bir satır okur. Geçersiz cevapta hata yazar ve false döner: komut
// iptal olur, menü tekrar gösterilir (LLR-UI-07). Giriş biterse (EOF) de false döner.
class Prompt {
public:
    Prompt(std::istream& in, std::ostream& out);

    std::istream& in();
    std::ostream& out();

    // Bir satır okur, baştaki ve sondaki boşlukları atar. Giriş bittiyse false.
    bool readLine(std::string& line);
    bool isClosed() const;

    // question yazar ve keys içindeki harflerden birini bekler (büyük/küçük fark etmez).
    // Boş satır def'i seçer (def 0 ise boş satır geçersizdir). choice büyük harftir.
    bool askLetter(const std::string& question, const std::string& keys, char def, char& choice);

    // min..max arası bir sayı. Boş satır def'i seçer (def < min ise boş satır geçersizdir).
    bool askNumber(const std::string& question, int min, int max, int def, int& value);

    // y/n. Boş satır def'i seçer.
    bool askYesNo(const std::string& question, bool def, bool& value);

    // (L)ight, (D)etector, (C)amera, (T)V, (S)ound System (LLR-UI-03)
    bool askDeviceType(DeviceType& type);

private:
    Prompt(const Prompt&);
    Prompt& operator=(const Prompt&);

    std::istream& in_;
    std::ostream& out_;
};

#endif

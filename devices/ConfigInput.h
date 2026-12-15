#ifndef MSH_CONFIG_INPUT_H
#define MSH_CONFIG_INPUT_H

#include <iosfwd>
#include <string>

// configure() fonksiyonlarının ortak soru yardımcısı (Light, Camera).
// "label [def]: " yazar ve bir satır okur. Boş satır girilirse result = def olur.
// Giriş biterse (EOF) false döner, result değişmez.
bool askText(std::istream& in, std::ostream& out, const std::string& label,
             const std::string& def, std::string& result);

#endif

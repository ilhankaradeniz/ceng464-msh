# My Sweet Home (MSH)

CENG-464 Design Patterns with C++ dönem projesi: menüyle yönetilen akıllı ev kontrol paneli.

- Dil: C++98
- Build: CMake
- VCS: git

## Klasörler

| Klasör | Sorumlu | İçerik |
|---|---|---|
| common/ | Developer 3 (herkes kullanır) | Logger |
| devices/ | Developer 1 | Light, Camera, TV, Sound System, Detector'lar, Alarm |
| core/ | Developer 2 | DeviceManager, Mode, State, bildirim, SmartHome |
| ui/ | Developer 3 | Menü, güvenlik ve algılama akışları |
| docs/ | Integrator | Rapor, LLR, class diagram |
| kök | Integrator | CMakeLists.txt, main.cpp |

### Bağımlılık yönü

```
main ──▶ ui ──▶ core ──▶ devices ──▶ common
```

Her modül sadece sağındakileri kullanabilir. Ters yönde `#include` yapmayın, döngüsel bağımlılık oluşur.

## Derleme

```
cmake -S . -B build
cmake --build build
./build/msh
```

Sadece kendi modülünüzü derlemek ve test etmek için (örnek: core):

```
cmake -S core -B build-core
cmake --build build-core
./build-core/core_test
```

Kendi branch'inizde push etmeden önce hem kendi modülünüzün hem de tüm projenin derlendiğini kontrol edin.


Yeni bir `.cpp` dosyası eklediğinizde kendi modülünüzün `CMakeLists.txt` dosyasındaki `add_library` listesine ekleyin.

## Branch'ler

- `main`: çalışan, demo verilebilir sürüm
- `integration`: modüllerin birleştirildiği branch (sadece integrator merge eder)
- `dev1-devices`, `dev2-core`, `dev3-ui`: developer branch'leri

## Kurallar

### Dil: C++98
- `auto`, `nullptr`, `override`, `std::thread`, smart pointer **yok**.
- Boş pointer için `NULL` kullanın.
- Alt sınıfta virtual fonksiyonun imzasını base class'takiyle **birebir aynı** yazın. `override` olmadığı için yanlış yazılırsa derleyici uyarmaz.
- Header'larda include guard kullanın (`#ifndef ... #define ... #endif`).

### Arayüz sözleşmesi
- Integrator'ın yazdığı header'lardaki (`Device.h`, `DeviceManager.h`, `Logger.h` ...) fonksiyon adlarını ve imzalarını değiştirmeyin, sadece gövdelerini yazın.
- Değişiklik gerekiyorsa önce integrator'a haber verin. Herkesi etkiler.

### Çalışma düzeni
- Herkes sadece kendi klasöründe ve kendi branch'inde çalışır.
- `main` ve `integration` branch'lerine doğrudan commit atılmaz. Merge'leri integrator yapar.
- Push etmeden önce kodunuzun derlendiğinden emin olun.

### Commit
- Format: `modül: ne yapıldı`
  Örnek: `devices: add Light class with Prototype clone()`
- Küçük ve sık commit atın. Hoca commit geçmişinin ekran görüntüsünü istiyor, olmazsa negatif puan var.
- Herkes kendi adıyla commit atsın. Bir kez ayarlamanız yeterli:
  ```
  git config --global user.name "Ad Soyad"
  git config --global user.email "github-mailiniz"
  ```

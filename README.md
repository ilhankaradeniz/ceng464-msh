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

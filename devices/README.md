# devices/ - Developer 1

Evdeki cihazlar, onları üreten factory'ler ve alarm. `common` dışında hiçbir modüle bağlı değildir. `core` ve `ui` bu modülü kullanır.

## Sınıflar

| Dosya | Sınıf | Görev |
|---|---|---|
| Device.h | `Device`, `DeviceObserver` | Tüm cihazların base class'ı: id, açık/kapalı, aktif/INACTIVE, observer listesi |
| Light.h | `Light` | Ad, renk, parlaklık (0-100) |
| ChinaLight.h | `ChinaLight` | Farklı konnektörlü ışık (0-255 seviye). `Device`'tan türemez |
| ChinaLightAdapter.h | `ChinaLightAdapter` | `ChinaLight`'ı normal bir `Light` gibi gösterir |
| Camera.h | `Camera` | Hareket algılama, FPS, gece görüşü |
| TV.h | `TV`, `SamsungTV`, `LGTV` | Marka TV'ler |
| SoundSystem.h | `SoundSystem` | Müzik sistemi |
| Detector.h | `Detector`, `SmokeDetector`, `GasDetector` | Kritik cihaz: açık başlar, kapatılamaz |
| Alarm.h | `Alarm` | Evdeki tek alarm. `Device`'tan türemez, `DeviceManager`'a eklenmez |
| DeviceFactory.h | `DeviceFactory` ve alt sınıfları, `DetectorFactory`, `SmokeGasDetectorFactory` | Cihaz üretimi |
| ConfigInput.h | `askText()` | `configure()` fonksiyonlarının ortak soru yardımcısı |

## Kullanılan pattern'ler

| Pattern | Nerede | Neden |
|---|---|---|
| Factory Method | `DeviceFactory::create()`; `LightFactory`, `CameraFactory`, `SamsungTVFactory`, `LGTVFactory`, `SoundSystemFactory`, `ChinaLightFactory` | Çağıran somut sınıfı bilmeden cihaz üretir (REQ5) |
| Abstract Factory | `DetectorFactory`, `SmokeGasDetectorFactory` | Duman ve gaz dedektörü aynı aileden birlikte üretilir (REQ5, senaryo adım 10) |
| Prototype | `Device::clone()`, her alt sınıfta | İlk cihazın ayarı sonrakilere kopyalanır (REQ10, adım 6, 8). Kopya: id 0, observer'sız, aktif; detektör açık, diğerleri kapalı başlar |
| Singleton | `Alarm::getInstance()` | Evde tek alarm olur, değiştirilemez (REQ6) |
| Adapter | `ChinaLightAdapter` | Farklı konnektörlü ışık sisteme normal ışık gibi bağlanır (REQ8, adım 30) |
| Observer (subject tarafı) | `Device::attach/detach`, `setInactive()` | Cihaz bozulunca observer'lara bir kez haber verir (REQ9, adım 27). Observer'ı `core` uygular |

## Kullanım

### Cihaz üretme ve kopyalama

```cpp
LightFactory factory;
Device* first = factory.create();
first->configure(std::cin, std::cout);   // adım 5: ad, renk, parlaklık sorulur
Device* second = first->clone();          // adım 6: aynı ayarlarla yeni ışık
```

`create()` ve `clone()` sahipliği çağırana verir; silme işi çağıranındır (`DeviceManager`).

### Dedektör ailesi (adım 10)

```cpp
SmokeGasDetectorFactory family;
Device* smoke = family.createSmokeDetector();
Device* gas = family.createGasDetector();
configureDetectorFamily(*smoke, *gas, std::cin, std::cout);
```

`configureDetectorFamily` adı yalnızca bir kez sorar (duman dedektörü üzerinden) ve aynı adı gaz dedektörüne de verir. Parametreler `Device&` olduğu için `DeviceManager`'daki işaretçilerle doğrudan çağrılabilir. Parametreler dedektör değilse ikinci ada dokunmaz.

### Alarm

```cpp
Alarm& alarm = Alarm::getInstance();
alarm.activate();     // "ALARM! The alarm is ringing."
alarm.deactivate();   // adım 25: kullanıcı onayladı
```

Mesajlar varsayılan olarak `std::cout`'a yazılır. Testlerde `alarm.setOutput(stream)` ile başka bir akışa yönlendirilebilir.

## Test

```
cmake --build build --config Debug
build/devices/Debug/devices_test.exe
```

Hata varsa program 1 döndürür ve CI kırmızıya döner.

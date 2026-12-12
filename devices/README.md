# devices/ - Developer 1

Evdeki cihazlar, onları üreten factory'ler ve alarm. `common` dışında hiçbir modüle bağlı değildir. `core` ve `ui` bu modülü kullanır.

## Sınıflar

| Dosya | Sınıf | Görev |
|---|---|---|
| Device.h | `Device`, `DeviceObserver` | Tüm cihazların base class'ı: id, açık/kapalı, aktif/INACTIVE, observer listesi |
| Light.h | `Light`, `PhilipsLight`, `OsramLight` | Marka ışıklar. Ad (label, ör. Chandelier), renk, parlaklık (0-100) |
| ChinaLight.h | `ChinaLight` | Farklı konnektörlü ışık (0-255 seviye, "Opple LED A60"). `Device`'tan türemez |
| ChinaLightAdapter.h | `ChinaLightAdapter` | `ChinaLight`'ı normal bir `Light` gibi gösterir |
| Camera.h | `Camera`, `HikvisionCamera`, `XiaomiCamera` | Hareket algılama, FPS, gece görüşü. `detectMotion()` ile hareket algılar |
| Sensor.h | `Sensor`, `SensorListener`, `SensorEvent` | Algılama yapan cihazların (Camera, Detector) ortak kısmı ve olay arayüzü |
| TV.h | `TV`, `SamsungTV`, `LGTV` | Marka TV'ler |
| SoundSystem.h | `SoundSystem` | Müzik sistemi |
| Detector.h | `Detector`, `SmokeDetector`, `GasDetector`, `SmokeGasDetector` | Kritik cihaz: açık başlar, kapatılamaz. Marka-model aileden gelir ("Kidde 29HD", "Kidde KN-COEG-3"), kullanıcının verdiği ad `getLabel()`. `SmokeGasDetector` duman ve gaz dedektörünü tek cihaz olarak tutar. `detectSmoke()`, `detectGas()` ile algılar |
| Alarm.h | `Alarm` | Evdeki tek alarm. `Device`'tan türemez, `DeviceManager`'a eklenmez |
| DeviceFactory.h | `DeviceFactory` ve alt sınıfları, `DetectorFactory`, `SmokeGasDetectorFactory`, `DetectorSystemFactory` | Cihaz üretimi |
| ConfigInput.h | `askText()` | `configure()` fonksiyonlarının ortak soru yardımcısı |

## Kullanılan pattern'ler

| Pattern | Nerede | Neden |
|---|---|---|
| Factory Method | `DeviceFactory::create()`; `PhilipsLightFactory`, `OsramLightFactory` (`LightFactory` = menü varsayılanı), `HikvisionCameraFactory`, `XiaomiCameraFactory` (`CameraFactory` = menü varsayılanı), `SamsungTVFactory`, `LGTVFactory`, `SoundSystemFactory`, `ChinaLightFactory`, `DetectorSystemFactory` | Çağıran somut sınıfı bilmeden cihaz üretir (REQ5) |
| Abstract Factory | `DetectorFactory`, `SmokeGasDetectorFactory` | Duman ve gaz dedektörü ayrı sınıflardır ama aynı aileden birlikte üretilir (REQ5, ödev 2.4, senaryo adım 10). Üretilen çift `SmokeGasDetector` içinde tek cihaz olarak sisteme eklenir |
| Prototype | `Device::clone()`, her alt sınıfta | İlk cihazın ayarı sonrakilere kopyalanır (REQ10, adım 6, 8). Kopya: id 0, observer'sız, aktif; detektör açık, diğerleri kapalı başlar |
| Singleton | `Alarm::getInstance()` | Evde tek alarm olur, değiştirilemez (REQ6) |
| Adapter | `ChinaLightAdapter` | Farklı konnektörlü ışık sisteme normal ışık gibi bağlanır (REQ8, adım 30) |
| Observer (subject tarafı) | `Device::attach/detach`, `setInactive()` | Cihaz bozulunca observer'lara bir kez haber verir (REQ9, adım 27). Observer'ı `core` uygular |
| Observer (sensör olayları) | `Sensor::addSensorListener`, `SensorListener` | Tetikleyici sensörün kendisindedir: kamera hareket, dedektör duman/gaz algılayınca listener'lara haber verir (REQ13, REQ14, adım 25, 26). Listener'ı (akışları) `ui` uygular |

## Ad ve marka-model

Ödev 2.4'e göre her cihazın adı marka ve modeldir: `Device::getName()` bunu döndürür ("Philips Hue White A60", "Hikvision DS-2CD1043", "Kidde 29HD + Kidde KN-COEG-3"). Senaryoda kullanıcının verdiği ad (adım 5: Chandelier, adım 10: S&G Detector) ışık ve dedektörde ayrı tutulur (`getLabel()`) ve `getInfo()`'da görünür. `configure()` sadece bu adı değiştirir, marka-model değişmez.

## Kullanım

### Cihaz üretme ve kopyalama

```cpp
LightFactory factory;
Device* first = factory.create();
first->configure(std::cin, std::cout);   // adım 5: ad, renk, parlaklık sorulur
Device* second = first->clone();          // adım 6: aynı ayarlarla yeni ışık
```

`create()` ve `clone()` sahipliği çağırana verir; silme işi çağıranındır (`DeviceManager`).

### Dedektör (adım 10)

```cpp
DetectorSystemFactory factory;                 // menüde (D)etector
Device* detector = factory.create();           // içeride SmokeGasDetectorFactory çifti üretir
detector->configure(std::cin, std::cout);      // "Detector name [S&G Detector]: " bir kez sorulur
home.addDevice(detector);                      // status: "Smoke and Gas Detector 1: on - S&G Detector (Smoke + Gas)"
```

Duman ve gaz dedektörü birlikte satıldığı için (ödev 2.4) quantity 1 bir çift demektir. Sisteme tek bir `DEV_DETECTOR` cihazı eklenir, ad tek kez sorulur ve iki dedektöre de verilir. Kritik cihazdır: açık başlar, `powerOff()` false döner.

### Sensör olayları (adım 25, 26)

Tetikleyici sensörün kendisindedir. Akışlar (ui) `SensorListener`'ı uygular ve SmartHome'daki cihaza bağlanır:

```cpp
class SecurityFlows : public SensorListener {
public:
    virtual void onSensorEvent(Device& sensor, SensorEvent event) {
        if (event == SENSOR_MOTION) { /* alarm 5 sn -> ışıklar 5 sn -> polis */ }
        else                        { /* alarm 10 sn -> ışıklar 1 sn aralıkla -> itfaiye */ }
    }
};

Camera* camera = dynamic_cast<Camera*>(home.getDevices(DEV_CAMERA)[0]);
camera->addSensorListener(&flows);
camera->detectMotion();                       // adım 26: "Camera 1" olayı gelir

SmokeGasDetector* detector = dynamic_cast<SmokeGasDetector*>(home.getDevices(DEV_DETECTOR)[0]);
detector->addSensorListener(&flows);
detector->detectSmoke();                      // adım 25: "Smoke and Gas Detector 1" olayı gelir
detector->resetTrigger();                     // kullanıcı onaylayınca
```

Bozuk sensör algılamaz. Kamera ayrıca kapalıyken ya da motion detection OFF iken algılamaz. Kopyalanan (clone) sensör listener'sız başlar.

### Alarm

```cpp
Alarm& alarm = Alarm::getInstance();
alarm.activate();     // "ALARM! The alarm is ringing."
alarm.deactivate();   // adım 25: kullanıcı onayladı
```

Adı `getName()`: "Bosch AMAX 2100". Mesajlar varsayılan olarak `std::cout`'a yazılır. Testlerde `alarm.setOutput(stream)` ile başka bir akışa yönlendirilebilir.

## Test

```
cmake --build build --config Debug
build/devices/Debug/devices_test.exe
```

Hata varsa program 1 döndürür ve CI kırmızıya döner.

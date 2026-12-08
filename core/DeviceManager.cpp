// GEÇİCİ İSKELET: Developer 2 bu dosyanın içini dolduracak.
#include "DeviceManager.h"
using namespace std;

DeviceManager::DeviceManager() : failureObserver_(NULL) {} // header'de tanımlı DeviceManager sınfıının constructor'u. devicemanager'in henuz haber verecegi kimse olmadigi icin failureObserver attribute'u null ayarladik.
DeviceManager::~DeviceManager() {
    for (vector<Device*>::size_type i = 0; i < devices_.size(); ++i) {
        delete devices_[i];
    }
    devices_.clear(); // listeyi bosaltir. pointerlar silinmis bellegi gosterdigi icin listede kalmamali.
} // Bellek sizintisizi olmamasi icin destructor calistiginda da yaratilan nesneler silinmelidir cunku cihazlarin sahibi DeviceManager'dir. delete = free. Delete cihazin kendi destructorunu cagirir. Elimizde Device* turu mevcut olmasina ragmen cihazin kendi destructoru cagirilir.

int DeviceManager::add(Device* device) { 
    if (device == NULL) {
        return 0; // add fonksiyonu bos pointer ile cagrildiginda programin cokmemesi icin.
    }
    
    int id = ++lastId_[device->getType()]; // pointer uzerinden nesneye erisip cihazin turunu verir ornegin DEV_LIGHT. ap'te anahtar daha once hic kullanilmamis ise deger otomatik 0 olur, ++ ile id'yi 1 den baslatiriz.
    // Map'ten o turun son id'sini aliriz. daha once DEV_LIGHT yaratilmis olsa bile ilk kez yaratilacak bir DEV_DETECTOR cihazinin id'si 1 olur. boylelikle cihazlar kendi turlerinde id degerleri alirlar.
    device->setId(id);  //cihaza id'sini veriyoruz. device'in setId fonksiyonu ile id'si olarak atariz.

    if (failureObserver_ != NULL) { // observer verildikten sonra gelen cihazları bağlıyor.
        device->attach(failureObserver_);
    }
    
    devices_.push_back(device); // cihazi listenin sonuna ekler. dizi dolarsa yeniden boyutlamayi vector otomatik olarak yapar.
    return id; 
}

bool DeviceManager::remove(DeviceType type, int id) { 
    for (size_t i = 0; i < devices_.size(); ++i) {
        if (devices_[i]->getType() == type && devices_[i]->getId() == id) { // find ile ayni
            delete devices_[i]; // cihazin kendisi bellekten silinir. bunu yapmazsak cihazi listeden silsek bile bellekte kalir.
            devices_.erase(devices_.begin() + i); // cihaz listeden cikar zaten bir onceki satirda sildigimiz icin bunu yapmazsak dangling pointer olurdu. erase adres degil konum ister, listeden cikardiktan sonra tum listeyi sola kaydirir.
            return true;
        }
    }

    return false; 
}

Device* DeviceManager::find(DeviceType type, int id) const { // const cunku sinifta bir degisiklik yapmiyoruz sadece ariyoruz, bunun sozunu vermek icin const.
    for (vector<Device*>::size_type i = 0; i < devices_.size(); ++i) { // dizi gezme dongusu
        if (devices_[i]->getType() == type && devices_[i]->getId() == id) { // hem tur hem id eslesmeli.
            return devices_[i]; // varsa adresi doner
        }
    }

    return NULL; // cihaz bulunmadiysa null doner.
}

vector<Device*> DeviceManager::getByType(DeviceType type) const { // tum device'lar arasindan sadece istedigimiz turden cihazlari bulup bir listeye ekler ve o listeyi geri dondurur.
    vector<Device*> result;

    for(vector<Device*>::size_type i = 0; i < devices_.size(); ++i) {
        if (devices_[i]->getType() == type) {
            result.push_back(devices_[i]); // devices'a tum fonksiyonlardan erisebiliyoruz cunku DeviceManager::func_name yapisi fonksiyonun DeviceManager sinifinin bir uyesi oldugunu belirtiyor.
        }
    }

    return result; // guvenlidir cunku result bir kopyadir orijinal liste degil.
}

const vector<Device*>& DeviceManager::getAll() const { // getByType gibi listeyi kopyalamaz, dogurdan orijinal listenin adresini dondurur ancak sadece okuma izni verir (const). 
    return devices_; 
}

void DeviceManager::setFailureObserver(DeviceObserver* observer) { // observer verildiği anda listede zaten olan cihazları bağlar
    for (size_t i = 0; i < devices_.size(); ++i) { // listedeki butun mevcut cihazlari geziyoruz
        if (failureObserver_ != NULL) // DeviceManager'in daha once kaydedilmis bir observer'i var mi diye bakariz.
            devices_[i]->detach(failureObserver_); // daha once verilen observer'i cihazlardan ayiriyoruz.
        if (observer != NULL)
            devices_[i]->attach(observer); // yeni observer'i cihazlara kayit ediyoruz.
    }
    failureObserver_ = observer;
}

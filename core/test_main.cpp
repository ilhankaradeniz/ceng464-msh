// core modülünün kendi testi (Developer 2).
#include <iostream>
#include <string>
#include "DeviceManager.h"

using namespace std;

// ---------------------------------------------------------------------------
// Küçük test altyapısı
// ---------------------------------------------------------------------------
static int g_checks = 0;
static int g_failures = 0;

#define CHECK(cond)                                               \
    do {                                                          \
        ++g_checks;                                               \
        if (!(cond)) {                                            \
            ++g_failures;                                         \
            cout << "  FAIL satir " << __LINE__ << ": " #cond << endl; \
        }                                                         \
    } while (0)

// check makrosu CHECK(x == 1) kosul yanlissa hangi satirda hangi kosul basarisiz bunu yazar.

// ---------------------------------------------------------------------------
// Sahte cihaz
// ---------------------------------------------------------------------------
class FakeDevice : public Device {
public:
    FakeDevice(DeviceType type, const string& name) : Device(type, name) {}

    virtual Device* clone() const { return new FakeDevice(type_, name_); }
    virtual string getInfo() const { return name_; }
};

// ---------------------------------------------------------------------------
// Testler
// ---------------------------------------------------------------------------
static void testIdsArePerType() {
    cout << "testIdsArePerType" << endl;
    DeviceManager dm;
    CHECK(dm.add(new FakeDevice(DEV_LIGHT, "Light")) == 1);
    CHECK(dm.add(new FakeDevice(DEV_LIGHT, "Light")) == 2);
    CHECK(dm.add(new FakeDevice(DEV_TV, "Samsung")) == 1);
    CHECK(dm.add(new FakeDevice(DEV_LIGHT, "Light")) == 3);
    CHECK(dm.getAll().size() == 4);
}

// Senaryo adım 5, 15, 29, 30: 10 ışık, 6 ve 2 silinir, yeni ışık "Light 11" olur.
static void testRemovedIdsAreNotReused() {
    cout << "testRemovedIdsAreNotReused" << endl;
    DeviceManager dm;
    for (int i = 0; i < 10; ++i) {
        dm.add(new FakeDevice(DEV_LIGHT, "Chandelier"));
    }

    CHECK(dm.remove(DEV_LIGHT, 6));
    CHECK(dm.remove(DEV_LIGHT, 2));
    CHECK(dm.add(new FakeDevice(DEV_LIGHT, "China Light")) == 11);

    CHECK(dm.getByType(DEV_LIGHT).size() == 9);
    CHECK(dm.find(DEV_LIGHT, 6) == NULL);
    CHECK(dm.find(DEV_LIGHT, 11) != NULL);
}

static void testRemoveAndFindMissing() {
    cout << "testRemoveAndFindMissing" << endl;
    DeviceManager dm;
    dm.add(new FakeDevice(DEV_LIGHT, "Light"));

    CHECK(!dm.remove(DEV_LIGHT, 99));   // olmayan id
    CHECK(!dm.remove(DEV_TV, 1));       // id var ama tür farklı
    CHECK(dm.find(DEV_TV, 1) == NULL);

    CHECK(dm.remove(DEV_LIGHT, 1));     // var olanı sil
    CHECK(!dm.remove(DEV_LIGHT, 1));    // ikinci kez silinemez
    CHECK(dm.getAll().empty());
}

int main() {
    testIdsArePerType();
    testRemovedIdsAreNotReused();
    testRemoveAndFindMissing();

    cout << (g_checks - g_failures) << "/" << g_checks << " kontrol gecti" << endl;
    return g_failures == 0 ? 0 : 1;

    
}
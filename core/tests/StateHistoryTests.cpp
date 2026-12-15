#include <iostream>
#include "TestFramework.h"
#include "StateHistory.h"

using namespace std;

static void testInitialState() {
    cout << "testInitialState" << endl;
    StateHistory h;
    CHECK(h.getCurrent().getType() == STATE_NORMAL);
    CHECK(h.getCurrent().getName() == "Normal");
    CHECK(!h.previous());   // başta geri gidilecek yer yok
    CHECK(!h.next());       // ileri gidilecek yer de yok
}

// Senaryo adım 21-23: Normal → Sleep → High Performance → Previous
static void testScenarioSteps21to23() {
    cout << "testScenarioSteps21to23" << endl;
    StateHistory h;

    h.setState(STATE_SLEEP);                                 // adım 21
    CHECK(h.getCurrent().getType() == STATE_SLEEP);

    h.setState(STATE_HIGH_PERFORMANCE);                      // adım 22
    CHECK(h.getCurrent().getType() == STATE_HIGH_PERFORMANCE);

    CHECK(h.previous());                                     // adım 23
    CHECK(h.getCurrent().getType() == STATE_SLEEP);
    CHECK(h.getCurrent().getName() == "Sleep");

    // High Performance "ileri" olarak saklandı
    CHECK(h.next());
    CHECK(h.getCurrent().getType() == STATE_HIGH_PERFORMANCE);
    CHECK(!h.next());
}

// Geri gittikten sonra yeni state seçilirse ilerisi silinir (tarayıcı kuralı).
static void testNewStateClearsForward() {
    cout << "testNewStateClearsForward" << endl;
    StateHistory h;
    h.setState(STATE_SLEEP);
    h.setState(STATE_HIGH_PERFORMANCE);
    h.previous();                         // Sleep'e döndük, High Perf ileride

    h.setState(STATE_LOW_POWER);          // [Normal, Sleep, LowPower]
    CHECK(h.getCurrent().getType() == STATE_LOW_POWER);
    CHECK(!h.next());                     // High Perf silindi

    CHECK(h.previous());
    CHECK(h.getCurrent().getType() == STATE_SLEEP);
    CHECK(h.previous());
    CHECK(h.getCurrent().getType() == STATE_NORMAL);
    CHECK(!h.previous());
}

// Aynı state tekrar seçilirse geçmişe eklenmez.
static void testSameStateIgnored() {
    cout << "testSameStateIgnored" << endl;
    StateHistory h;
    h.setState(STATE_SLEEP);
    h.setState(STATE_SLEEP);              // [Normal, Sleep] kalmalı

    CHECK(h.previous());
    CHECK(h.getCurrent().getType() == STATE_NORMAL);
    CHECK(!h.previous());
}

void runStateHistoryTests() {
    cout << "[StateHistory]" << endl;
    testInitialState();
    testScenarioSteps21to23();
    testNewStateClearsForward();
    testSameStateIgnored();
}
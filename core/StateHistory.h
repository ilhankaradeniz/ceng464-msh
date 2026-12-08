#ifndef MSH_STATE_HISTORY_H
#define MSH_STATE_HISTORY_H

#include <vector>
#include "State.h"

// Memento: geçmişteki bir state'in kaydı.
class StateMemento {
public:
    explicit StateMemento(StateType state) : state_(state) {}
    StateType getState() const { return state_; }

private:
    StateType state_;
};

// Caretaker: state geçmişini saklar ve şu anki state'i tutar (REQ11, REQ12).
// Tarayıcıdaki geri/ileri mantığı: liste + imleç.
class StateHistory {
public:
    StateHistory();     // Normal state ile başlar
    ~StateHistory();

    // Yeni state'e geçer. İmlecin ilerisindeki geçmiş silinir.
    void setState(StateType state);

    // Geçmişte bir geri / ileri gider. Gidilecek yer yoksa false döner.
    bool previous();
    bool next();

    const SystemState& getCurrent() const;

private:
    StateHistory(const StateHistory&);
    StateHistory& operator=(const StateHistory&);

    void restore(const StateMemento& memento);

    std::vector<StateMemento> history_;
    std::vector<StateMemento>::size_type cursor_;
    SystemState* current_;
};

#endif
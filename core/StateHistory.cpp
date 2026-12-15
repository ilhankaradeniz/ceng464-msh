#include "StateHistory.h"

using namespace std;

StateHistory::StateHistory() : cursor_(0), current_(NULL) { // current = NULl cunku restore() icindeki delete current_ satiri aksi halde programi cokertebilirdi. delete NULL ise guvenli.
    history_.push_back(StateMemento(STATE_NORMAL)); // sistem normal state ile baslamali
    restore(history_[cursor_]); // suanki state nesnesini olusturduk
}

StateHistory::~StateHistory() {
    delete current_;
}

void StateHistory::setState(StateType state) {
    if (state == current_->getType()) {
        return;     // zaten bu state'teyiz, geçmişe tekrar ekleme
    }
    history_.erase(history_.begin() + cursor_ + 1, history_.end());
    history_.push_back(StateMemento(state));
    cursor_ = history_.size() - 1;
    restore(history_[cursor_]);
}

bool StateHistory::previous() {
    if (cursor_ == 0) {
        return false;
    }
    --cursor_;
    restore(history_[cursor_]);
    return true;
}

bool StateHistory::next() {
    if (cursor_ + 1 >= history_.size()) {
        return false;
    }
    ++cursor_;
    restore(history_[cursor_]);
    return true;
}

const SystemState& StateHistory::getCurrent() const {
    return *current_;
}

void StateHistory::restore(const StateMemento& memento) {
    SystemState* state = createState(memento.getState());
    delete current_;
    current_ = state;
}
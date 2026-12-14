#include "history_stack.h"

bool HistoryStack::push(const HistoryEntry& entry) {
    if (top_ >= kCapacity - 1) {
        return false;
    }
    ++top_;
    items_[top_] = entry;
    return true;
}

bool HistoryStack::pop(HistoryEntry& out) {
    if (top_ < 0) {
        return false;
    }
    out = items_[top_];
    --top_;
    return true;
}

bool HistoryStack::peek(HistoryEntry& out) const {
    if (top_ < 0) {
        return false;
    }
    out = items_[top_];
    return true;
}

bool HistoryStack::isEmpty() const {
    return top_ < 0;
}

bool HistoryStack::isFull() const {
    return top_ >= kCapacity - 1;
}

int HistoryStack::size() const {
    return top_ + 1;
}

void HistoryStack::clear() {
    top_ = -1;
}

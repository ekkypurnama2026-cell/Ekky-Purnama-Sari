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

std::vector<HistoryEntry> HistoryStack::toVector() const {
    std::vector<HistoryEntry> entries;
    for (int i = 0; i <= top_; ++i) {
        entries.push_back(items_[i]);
    }
    return entries;
}

void HistoryStack::clear() {
    top_ = -1;
}

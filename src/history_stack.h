#pragma once

#include "candidate.h"

#include <string>

struct HistoryEntry {
    std::string aksi;
    std::string detail;
    bool hasSnapshot = false;
    Candidate snapshot;
};

class HistoryStack {
public:
    static const int kCapacity = 100;

    bool push(const HistoryEntry& entry);
    bool pop(HistoryEntry& out);
    bool peek(HistoryEntry& out) const;
    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    void clear();

private:
    HistoryEntry items_[kCapacity];
    int top_ = -1;
};

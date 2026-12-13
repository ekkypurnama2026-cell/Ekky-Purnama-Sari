#pragma once

#include "candidate.h"

#include <iosfwd>

struct Node {
    Candidate data;
    Node* next = nullptr;
};

class LinkedList {
public:
    LinkedList() = default;
    ~LinkedList();

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
    LinkedList(LinkedList&& other) noexcept;
    LinkedList& operator=(LinkedList&& other) noexcept;

    bool insert(const Candidate& candidate);
    bool insertAt(int position, const Candidate& candidate);
    bool updateById(int id, const Candidate& candidate);
    bool removeById(int id);

    Node* findById(int id);
    const Node* findById(int id) const;
    bool idExists(int id) const;

    void display(std::ostream& out) const;
    int count() const;
    bool empty() const;
    Node* head();
    const Node* head() const;
    void clear();
    void swap(LinkedList& other) noexcept;

private:
    Node* head_ = nullptr;
    int count_ = 0;
};

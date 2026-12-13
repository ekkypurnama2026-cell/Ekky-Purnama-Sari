#include "linked_list.h"

#include <iomanip>
#include <new>
#include <ostream>
#include <utility>

LinkedList::~LinkedList() {
    clear();
}

LinkedList::LinkedList(LinkedList&& other) noexcept
    : head_(other.head_), count_(other.count_) {
    other.head_ = nullptr;
    other.count_ = 0;
}

LinkedList& LinkedList::operator=(LinkedList&& other) noexcept {
    if (this != &other) {
        clear();
        head_ = other.head_;
        count_ = other.count_;
        other.head_ = nullptr;
        other.count_ = 0;
    }
    return *this;
}

bool LinkedList::insert(const Candidate& candidate) {
    return insertAt(count_, candidate);
}

bool LinkedList::insertAt(int position, const Candidate& candidate) {
    if (candidate.id <= 0) {
        return false;
    }
    if (position < 0 || position > count_) {
        return false;
    }
    if (idExists(candidate.id)) {
        return false;
    }

    Node* node = new (std::nothrow) Node;
    if (node == nullptr) {
        return false;
    }
    node->data = candidate;
    node->next = nullptr;

    if (position == 0) {
        node->next = head_;
        head_ = node;
    } else {
        Node* previous = head_;
        for (int i = 0; i < position - 1; ++i) {
            previous = previous->next;
        }
        node->next = previous->next;
        previous->next = node;
    }
    ++count_;
    return true;
}

bool LinkedList::updateById(int id, const Candidate& candidate) {
    if (candidate.id <= 0) {
        return false;
    }
    Node* node = findById(id);
    if (node == nullptr) {
        return false;
    }
    if (candidate.id != id && idExists(candidate.id)) {
        return false;
    }
    node->data = candidate;
    return true;
}

bool LinkedList::removeById(int id) {
    Node* previous = nullptr;
    Node* current = head_;
    while (current != nullptr && current->data.id != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;
    }
    if (previous == nullptr) {
        head_ = current->next;
    } else {
        previous->next = current->next;
    }
    delete current;
    --count_;
    return true;
}

Node* LinkedList::findById(int id) {
    Node* current = head_;
    while (current != nullptr) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

const Node* LinkedList::findById(int id) const {
    const Node* current = head_;
    while (current != nullptr) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool LinkedList::idExists(int id) const {
    return findById(id) != nullptr;
}

void LinkedList::display(std::ostream& out) const {
    if (head_ == nullptr) {
        out << "List kosong\n";
        return;
    }

    out << "ID | Nama | Wilayah | Pendapatan | Tanggungan | Rumah | Aset | Bantuan | "
           "IPK | Prestasi | Kontribusi | Generasi | Belum\n";
    for (const Node* current = head_; current != nullptr; current = current->next) {
        const Candidate& candidate = current->data;
        out << candidate.id << " | " << candidate.nama << " | " << candidate.wilayah << " | "
            << candidate.pendapatan_per_kapita << " | " << candidate.tanggungan << " | "
            << candidate.kondisi_rumah << " | " << candidate.aset << " | "
            << candidate.bantuan_sosial << " | " << std::fixed << std::setprecision(2)
            << candidate.ipk << " | " << candidate.prestasi << " | " << candidate.kontribusi
            << " | " << candidate.generasi_pertama << " | " << candidate.belum_pernah_beasiswa
            << "\n";
    }
}

int LinkedList::count() const {
    return count_;
}

bool LinkedList::empty() const {
    return count_ == 0;
}

Node* LinkedList::head() {
    return head_;
}

const Node* LinkedList::head() const {
    return head_;
}

void LinkedList::clear() {
    Node* current = head_;
    while (current != nullptr) {
        Node* next = current->next;
        delete current;
        current = next;
    }
    head_ = nullptr;
    count_ = 0;
}

void LinkedList::swap(LinkedList& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(count_, other.count_);
}

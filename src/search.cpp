#include "search.h"

std::vector<Candidate> linearSearchById(const LinkedList& list, int targetId) {
    std::vector<Candidate> results;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        if (node->data.id == targetId) {
            results.push_back(node->data);
        }
    }
    return results;
}

std::vector<Candidate> linearSearchByWilayah(const LinkedList& list,
                                             const std::string& targetWilayah) {
    std::vector<Candidate> results;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        if (node->data.wilayah == targetWilayah) {
            results.push_back(node->data);
        }
    }
    return results;
}

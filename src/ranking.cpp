#include "ranking.h"

#include <cmath>
#include <iomanip>
#include <ostream>
#include <utility>

bool morePriority(const Candidate& left, const Candidate& right) {
    if (std::fabs(left.skor_akhir - right.skor_akhir) > kScoreEpsilon) {
        return left.skor_akhir > right.skor_akhir;
    }
    if (std::fabs(left.skor_E - right.skor_E) > kScoreEpsilon) {
        return left.skor_E > right.skor_E;
    }
    return left.id < right.id;
}

void selectionSortByFinalScore(std::vector<Candidate>& candidates) {
    const int size = static_cast<int>(candidates.size());
    for (int i = 0; i < size - 1; ++i) {
        int selected = i;
        for (int j = i + 1; j < size; ++j) {
            if (morePriority(candidates[static_cast<std::size_t>(j)],
                             candidates[static_cast<std::size_t>(selected)])) {
                selected = j;
            }
        }
        if (selected != i) {
            std::swap(candidates[static_cast<std::size_t>(i)],
                      candidates[static_cast<std::size_t>(selected)]);
        }
    }
}

std::vector<Candidate> buildRanking(const LinkedList& list) {
    std::vector<Candidate> ranking;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        if (node->data.status == Status::VALID) {
            ranking.push_back(node->data);
        }
    }
    selectionSortByFinalScore(ranking);
    return ranking;
}

void displayRanking(const std::vector<Candidate>& ranking, std::ostream& out) {
    if (ranking.empty()) {
        out << "Ranking kosong: tidak ada record VALID.\n";
        return;
    }

    const std::ios::fmtflags oldFlags = out.flags();
    const std::streamsize oldPrecision = out.precision();

    out << std::fixed << std::setprecision(2);
    out << "Peringkat | ID | Nama | Wilayah | E | P | R | S\n";
    int rank = 1;
    for (const Candidate& candidate : ranking) {
        out << rank << " | " << candidate.id << " | " << candidate.nama << " | "
            << candidate.wilayah << " | " << candidate.skor_E << " | " << candidate.skor_P
            << " | " << candidate.skor_R << " | " << candidate.skor_akhir << "\n";
        ++rank;
    }

    out.flags(oldFlags);
    out.precision(oldPrecision);
}

void displayExcluded(const LinkedList& list, std::ostream& out) {
    bool hasExcluded = false;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        if (node->data.status == Status::VALID) {
            continue;
        }
        if (!hasExcluded) {
            out << "Record tidak masuk ranking:\n";
            out << "ID | Nama | Status | Alasan\n";
            hasExcluded = true;
        }
        out << node->data.id << " | " << node->data.nama << " | "
            << statusToString(node->data.status) << " | " << node->data.alasan_status << "\n";
    }
    if (!hasExcluded) {
        out << "Tidak ada record DATA_INCOMPLETE/INVALID.\n";
    }
}

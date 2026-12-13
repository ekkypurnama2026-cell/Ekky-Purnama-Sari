#include "csv_loader.h"
#include "linked_list.h"
#include "ranking.h"
#include "search.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

struct TestState {
    int passed = 0;
    int failed = 0;
};

void check(TestState& state, bool condition, const std::string& name) {
    if (condition) {
        ++state.passed;
        std::cout << "[PASS] " << name << '\n';
    } else {
        ++state.failed;
        std::cout << "[FAIL] " << name << '\n';
    }
}

Candidate makeCandidate(int id, double finalScore, double economicScore) {
    Candidate candidate;
    candidate.id = id;
    candidate.nama = "Calon-" + std::to_string(id);
    candidate.wilayah = (id % 2 == 0) ? "REGION_02" : "REGION_01";
    candidate.pendapatan_per_kapita = static_cast<long long>(id) * 100000;
    candidate.tanggungan = id % 5;
    candidate.kondisi_rumah = "SEDERHANA_SEMI_PERMANEN";
    candidate.aset = "TERBATAS";
    candidate.bantuan_sosial = "MENERIMA";
    candidate.ipk = 3.00;
    candidate.prestasi = "INSTITUSI_PRODI";
    candidate.kontribusi = "SEDANG";
    candidate.generasi_pertama = "YA";
    candidate.belum_pernah_beasiswa = "BELUM_PERNAH";
    candidate.data_origin = "SYNTHETIC";
    candidate.seed = 42;
    candidate.skor_E = economicScore;
    candidate.skor_P = 60.0;
    candidate.skor_R = 50.0;
    candidate.skor_akhir = finalScore;
    candidate.status = Status::VALID;
    return candidate;
}

std::string idsToString(const std::vector<Candidate>& candidates) {
    std::string result;
    for (const Candidate& candidate : candidates) {
        if (!result.empty()) {
            result += ",";
        }
        result += std::to_string(candidate.id);
    }
    return result;
}

void testComparator(TestState& state) {
    check(state, morePriority(makeCandidate(1, 90.0, 80.0), makeCandidate(2, 80.0, 90.0)),
          "comparator: skor akhir lebih tinggi menang");
    check(state, !morePriority(makeCandidate(2, 80.0, 90.0), makeCandidate(1, 90.0, 80.0)),
          "comparator: skor akhir lebih rendah kalah");
    check(state, morePriority(makeCandidate(1, 90.0, 80.0), makeCandidate(2, 90.0, 70.0)),
          "comparator: tie skor akhir, M1 lebih tinggi menang");
    check(state, morePriority(makeCandidate(1, 90.0, 80.0), makeCandidate(2, 90.0, 80.0)),
          "comparator: tie skor dan M1, ID lebih kecil menang");
    check(state, !morePriority(makeCandidate(2, 90.0, 80.0), makeCandidate(1, 90.0, 80.0)),
          "comparator: ID lebih besar kalah");

    check(state, !morePriority(makeCandidate(1, 90.0000000005, 80.0),
                               makeCandidate(2, 90.0, 90.0)),
          "comparator: selisih <= epsilon dianggap tie skor");
    check(state, morePriority(makeCandidate(2, 90.0, 90.0),
                              makeCandidate(1, 90.0000000005, 80.0)),
          "comparator: tie skor memakai M1");
    check(state, morePriority(makeCandidate(1, 90.000000002, 0.0),
                              makeCandidate(2, 90.0, 100.0)),
          "comparator: selisih > epsilon memakai skor akhir");
}

void testSelectionSort(TestState& state) {
    std::vector<Candidate> empty;
    selectionSortByFinalScore(empty);
    check(state, empty.empty(), "sort: data kosong tidak berubah");

    std::vector<Candidate> one = {makeCandidate(7, 75.0, 50.0)};
    selectionSortByFinalScore(one);
    check(state, idsToString(one) == "7", "sort: satu elemen tetap");

    std::vector<Candidate> reversed = {
        makeCandidate(1, 10.0, 10.0),
        makeCandidate(2, 20.0, 20.0),
        makeCandidate(3, 30.0, 30.0),
        makeCandidate(4, 40.0, 40.0)};
    selectionSortByFinalScore(reversed);
    check(state, idsToString(reversed) == "4,3,2,1", "sort: urutan terbalik menjadi menurun");

    std::vector<Candidate> ties = {
        makeCandidate(1, 80.0, 70.0),
        makeCandidate(2, 95.0, 80.0),
        makeCandidate(3, 80.0, 90.0),
        makeCandidate(4, 80.0000000005, 10.0),
        makeCandidate(5, 95.0, 85.0),
        makeCandidate(6, 70.0, 100.0)};
    selectionSortByFinalScore(ties);
    check(state, idsToString(ties) == "5,2,3,1,4,6",
          "sort: tie skor, M1, dan ID sesuai aturan");

    bool recordsUtuh = true;
    for (const Candidate& candidate : ties) {
        const std::string expectedName = "Calon-" + std::to_string(candidate.id);
        const long long expectedIncome = static_cast<long long>(candidate.id) * 100000;
        if (candidate.nama != expectedName ||
            candidate.pendapatan_per_kapita != expectedIncome) {
            recordsUtuh = false;
        }
    }
    check(state, recordsUtuh, "sort: seluruh record ikut bertukar");

    const std::string firstOrder = idsToString(ties);
    selectionSortByFinalScore(ties);
    check(state, idsToString(ties) == firstOrder, "sort: hasil deterministik saat diulang");
}

void testBuildRanking(TestState& state) {
    LinkedList list;
    list.insert(makeCandidate(1, 50.0, 50.0));
    Candidate invalid = makeCandidate(2, 100.0, 100.0);
    invalid.status = Status::INVALID;
    list.insert(invalid);
    Candidate incomplete = makeCandidate(3, 90.0, 90.0);
    incomplete.status = Status::DATA_INCOMPLETE;
    list.insert(incomplete);
    list.insert(makeCandidate(4, 80.0, 80.0));

    const std::vector<Candidate> ranking = buildRanking(list);
    check(state, idsToString(ranking) == "4,1", "ranking: hanya VALID dan terurut");
    check(state, ranking.size() == 2, "ranking: jumlah record VALID");

    LinkedList nonValid;
    Candidate onlyInvalid = makeCandidate(9, 100.0, 100.0);
    onlyInvalid.status = Status::INVALID;
    nonValid.insert(onlyInvalid);
    check(state, buildRanking(nonValid).empty(), "ranking: tanpa VALID menghasilkan kosong");

    LinkedList emptyList;
    check(state, buildRanking(emptyList).empty(), "ranking: list kosong menghasilkan kosong");
}

void testRankingDataset(TestState& state) {
    LinkedList list;
    LoadResult result;
    const bool loaded = loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result);
    check(state, loaded && result.recordsLoaded == 30, "ranking dataset: load 30 record");

    const std::vector<Candidate> ranking = buildRanking(list);
    check(state, ranking.size() == 30, "ranking dataset: 30 record VALID");
    check(state, !ranking.empty() && ranking.front().id == 1,
          "ranking dataset: skor default tie memakai ID menaik");
    check(state, !ranking.empty() && ranking.back().id == 30,
          "ranking dataset: ID terbesar di akhir");
}

void testLinearSearch(TestState& state) {
    LinkedList list;
    list.insert(makeCandidate(1, 70.0, 70.0));
    list.insert(makeCandidate(2, 80.0, 80.0));
    list.insert(makeCandidate(3, 90.0, 90.0));
    list.insert(makeCandidate(4, 60.0, 60.0));

    const std::vector<Candidate> found = linearSearchById(list, 3);
    check(state, found.size() == 1, "search ID: target ditemukan satu");
    check(state, !found.empty() && found.front().nama == "Calon-3",
          "search ID: record yang ditemukan benar");

    const std::vector<Candidate> notFound = linearSearchById(list, 99);
    check(state, notFound.empty(), "search ID: target tidak ditemukan");

    const std::vector<Candidate> head = linearSearchById(list, 1);
    check(state, head.size() == 1 && head.front().id == 1, "search ID: target di head");

    const std::vector<Candidate> tail = linearSearchById(list, 4);
    check(state, tail.size() == 1 && tail.front().id == 4, "search ID: target di tail");

    const std::vector<Candidate> region = linearSearchByWilayah(list, "REGION_02");
    check(state, idsToString(region) == "2,4", "search wilayah: semua kecocokan");

    const std::vector<Candidate> regionNotFound = linearSearchByWilayah(list, "REGION_99");
    check(state, regionNotFound.empty(), "search wilayah: target tidak ditemukan");

    LinkedList emptyList;
    check(state, linearSearchById(emptyList, 1).empty(), "search ID: list kosong");
    check(state, linearSearchByWilayah(emptyList, "REGION_01").empty(),
          "search wilayah: list kosong");
}

void testSearchDataset(TestState& state) {
    LinkedList list;
    LoadResult result;
    loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result);

    const std::vector<Candidate> idFound = linearSearchById(list, 12);
    check(state, idFound.size() == 1 && idFound.front().id == 12,
          "search dataset: ID 12 ditemukan");
    check(state, linearSearchById(list, 999).empty(), "search dataset: ID 999 tidak ditemukan");

    const std::vector<Candidate> region = linearSearchByWilayah(list, "REGION_06");
    check(state, region.size() == 2, "search dataset: REGION_06 memiliki 2 record");
}

}  // namespace

int main() {
    TestState state;

    testComparator(state);
    testSelectionSort(state);
    testBuildRanking(state);
    testRankingDataset(state);
    testLinearSearch(state);
    testSearchDataset(state);

    std::cout << "\nRingkasan: " << state.passed << " PASS, " << state.failed << " FAIL\n";
    return state.failed == 0 ? 0 : 1;
}

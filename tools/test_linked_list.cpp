#include "csv_loader.h"
#include "linked_list.h"

#include <iostream>
#include <sstream>
#include <string>
#include <utility>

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

Candidate makeCandidate(int id) {
    Candidate candidate;
    candidate.id = id;
    candidate.nama = "Calon-" + std::to_string(id);
    candidate.wilayah = "REGION_01";
    candidate.pendapatan_per_kapita = 500000;
    candidate.tanggungan = 0;
    candidate.kondisi_rumah = "PERMANEN_LAYAK";
    candidate.aset = "MEMADAI";
    candidate.bantuan_sosial = "MENERIMA";
    candidate.ipk = 3.50;
    candidate.prestasi = "INSTITUSI_PRODI";
    candidate.kontribusi = "SEDANG";
    candidate.generasi_pertama = "YA";
    candidate.belum_pernah_beasiswa = "BELUM_PERNAH";
    candidate.data_origin = "SYNTHETIC";
    candidate.seed = 42;
    candidate.status = Status::VALID;
    return candidate;
}

std::string idsToString(const LinkedList& list) {
    std::string result;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        if (!result.empty()) {
            result += ",";
        }
        result += std::to_string(node->data.id);
    }
    return result;
}

bool hasIds(const LinkedList& list, const std::string& expected) {
    return idsToString(list) == expected;
}

void testEmptyList(TestState& state) {
    LinkedList list;
    check(state, list.empty(), "list kosong: empty() true");
    check(state, list.count() == 0, "list kosong: count 0");
    check(state, list.head() == nullptr, "list kosong: head nullptr");
    check(state, list.findById(1) == nullptr, "list kosong: findById nullptr");
    check(state, !list.removeById(1), "list kosong: removeById false");
    check(state, !list.updateById(1, makeCandidate(1)), "list kosong: updateById false");

    std::ostringstream output;
    list.display(output);
    check(state, output.str() == "List kosong\n", "list kosong: display pesan");
}

void testOneNode(TestState& state) {
    LinkedList list;
    check(state, list.insert(makeCandidate(1)), "satu node: insert");
    check(state, list.count() == 1, "satu node: count 1");
    check(state, !list.empty(), "satu node: empty() false");
    check(state, list.head() != nullptr, "satu node: head tidak null");
    check(state, list.head()->data.id == 1, "satu node: data head");
    check(state, list.idExists(1), "satu node: idExists true");
    check(state, !list.idExists(2), "satu node: idExists false");
    check(state, !list.insert(makeCandidate(1)), "satu node: ID duplikat ditolak");
}

void testInsertAtAndTraversal(TestState& state) {
    LinkedList list;
    check(state, list.insert(makeCandidate(1)), "banyak node: insert 1");
    check(state, list.insert(makeCandidate(2)), "banyak node: insert 2");
    check(state, list.insert(makeCandidate(3)), "banyak node: insert 3");
    check(state, hasIds(list, "1,2,3"), "banyak node: traversal awal");

    check(state, list.insertAt(0, makeCandidate(9)), "insertAt awal");
    check(state, hasIds(list, "9,1,2,3"), "insertAt awal: traversal");

    check(state, list.insertAt(list.count(), makeCandidate(4)), "insertAt akhir");
    check(state, hasIds(list, "9,1,2,3,4"), "insertAt akhir: traversal");

    check(state, list.insertAt(2, makeCandidate(99)), "insertAt tengah");
    check(state, hasIds(list, "9,1,99,2,3,4"), "insertAt tengah: traversal");

    check(state, !list.insertAt(-1, makeCandidate(50)), "insertAt posisi negatif ditolak");
    check(state, !list.insertAt(list.count() + 1, makeCandidate(51)),
          "insertAt posisi melebihi count ditolak");
    check(state, !list.insert(makeCandidate(99)), "insert ID duplikat ditolak");
    check(state, !list.insert(makeCandidate(0)), "insert ID nol ditolak");
    check(state, list.count() == 6, "insertAt: count tetap konsisten");
}

void testUpdate(TestState& state) {
    LinkedList list;
    list.insert(makeCandidate(1));
    list.insert(makeCandidate(2));
    list.insert(makeCandidate(3));

    Candidate updated = makeCandidate(2);
    updated.nama = "Calon-Diperbarui";
    updated.ipk = 4.00;
    check(state, list.updateById(2, updated), "update: ID ditemukan");
    check(state, list.findById(2)->data.nama == "Calon-Diperbarui", "update: nama berubah");
    check(state, list.findById(2)->data.ipk > 3.99, "update: IPK berubah");

    check(state, !list.updateById(99, makeCandidate(99)), "update: ID tidak ditemukan");
    Candidate duplicateId = makeCandidate(1);
    check(state, !list.updateById(2, duplicateId), "update: ID baru duplikat ditolak");

    Candidate sameId = makeCandidate(2);
    sameId.nama = "Calon-Sama";
    check(state, list.updateById(2, sameId), "update: ID sama tetap diterima");
}

void testDelete(TestState& state) {
    LinkedList list;
    for (int id = 1; id <= 5; ++id) {
        list.insert(makeCandidate(id));
    }

    check(state, list.removeById(1), "delete head");
    check(state, hasIds(list, "2,3,4,5"), "delete head: traversal");

    check(state, list.removeById(3), "delete tengah");
    check(state, hasIds(list, "2,4,5"), "delete tengah: traversal");

    check(state, list.removeById(5), "delete tail");
    check(state, hasIds(list, "2,4"), "delete tail: traversal");

    check(state, !list.removeById(99), "delete ID tidak ditemukan");
    check(state, list.count() == 2, "delete: count konsisten");

    check(state, list.removeById(2), "delete sisa head");
    check(state, list.removeById(4), "delete sisa tail");
    check(state, list.empty(), "delete semua: list kosong");
    check(state, list.head() == nullptr, "delete semua: head nullptr");
}

void testClearAndMove(TestState& state) {
    LinkedList list;
    for (int id = 1; id <= 3; ++id) {
        list.insert(makeCandidate(id));
    }
    list.clear();
    check(state, list.empty(), "clear: list kosong");
    check(state, list.count() == 0, "clear: count 0");
    check(state, list.head() == nullptr, "clear: head nullptr");
    check(state, !list.idExists(1), "clear: node lama tidak ditemukan");

    LinkedList source;
    source.insert(makeCandidate(10));
    source.insert(makeCandidate(11));
    LinkedList moved(std::move(source));
    check(state, hasIds(moved, "10,11"), "move constructor: data pindah");
    check(state, source.empty() && source.head() == nullptr, "move constructor: source kosong");

    LinkedList assigned;
    assigned.insert(makeCandidate(20));
    assigned = std::move(moved);
    check(state, hasIds(assigned, "10,11"), "move assignment: data pindah");
    check(state, moved.empty() && moved.head() == nullptr, "move assignment: source kosong");
}

void testLoadMainDataset(TestState& state) {
    LinkedList list;
    LoadResult result;
    const bool loaded = loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result);
    check(state, loaded, "load 30 record: berhasil");
    check(state, result.success, "load 30 record: result success");
    check(state, result.recordsLoaded == 30, "load 30 record: recordsLoaded 30");
    check(state, result.errorLine == 0, "load 30 record: tanpa error line");
    check(state, list.count() == 30, "load 30 record: count 30");
    check(state, list.findById(1) != nullptr, "load 30 record: ID 1 ada");
    check(state, list.findById(30) != nullptr, "load 30 record: ID 30 ada");
    check(state, list.findById(31) == nullptr, "load 30 record: ID 31 tidak ada");
    check(state, list.findById(1)->data.data_origin == "SYNTHETIC",
          "load 30 record: metadata SYNTHETIC");
    check(state, list.findById(1)->data.status == Status::VALID,
          "load 30 record: status VALID");
}

void testMalformedTransactional(TestState& state) {
    LinkedList list;
    list.insert(makeCandidate(99));
    LoadResult result;
    const bool loaded = loadCandidatesFromCsv("data/fixtures/malformed_row.csv", list, result);
    check(state, !loaded, "malformed: load gagal");
    check(state, !result.success, "malformed: result gagal");
    check(state, result.errorLine == 4, "malformed: nomor baris 4");
    check(state, list.count() == 1, "malformed: target tidak berubah");
    check(state, list.idExists(99), "malformed: data lama tetap ada");
    check(state, !list.idExists(1) && !list.idExists(2), "malformed: tidak ada record parsial");
}

void testDuplicateTransactional(TestState& state) {
    LinkedList list;
    LoadResult result;
    const bool loaded = loadCandidatesFromCsv("data/fixtures/duplicate_id.csv", list, result);
    check(state, !loaded, "duplikat CSV: load gagal");
    check(state, !result.success, "duplikat CSV: result gagal");
    check(state, result.errorLine == 3, "duplikat CSV: nomor baris 3");
    check(state, list.empty(), "duplikat CSV: target tetap kosong");
}

void testMissingFile(TestState& state) {
    LinkedList list;
    LoadResult result;
    const bool loaded = loadCandidatesFromCsv("data/fixtures/tidak_ada.csv", list, result);
    check(state, !loaded, "file tidak ada: load gagal");
    check(state, !result.success, "file tidak ada: result gagal");
    check(state, list.empty(), "file tidak ada: target tetap kosong");
}

}  // namespace

int main() {
    TestState state;

    testEmptyList(state);
    testOneNode(state);
    testInsertAtAndTraversal(state);
    testUpdate(state);
    testDelete(state);
    testClearAndMove(state);
    testLoadMainDataset(state);
    testMalformedTransactional(state);
    testDuplicateTransactional(state);
    testMissingFile(state);

    std::cout << "\nRingkasan: " << state.passed << " PASS, " << state.failed << " FAIL\n";
    return state.failed == 0 ? 0 : 1;
}

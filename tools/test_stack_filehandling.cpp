#include "csv_loader.h"
#include "history_stack.h"
#include "linked_list.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>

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

Candidate makeCandidate(int id, const std::string& name) {
    Candidate c;
    c.id = id;
    c.nama = name;
    c.wilayah = "REGION_01";
    c.pendapatan_per_kapita = 1000000;
    c.tanggungan = 2;
    c.kondisi_rumah = "SEDERHANA_SEMI_PERMANEN";
    c.aset = "TERBATAS";
    c.bantuan_sosial = "MENERIMA";
    c.ipk = 3.50;
    c.prestasi = "INSTITUSI_PRODI";
    c.kontribusi = "SEDANG";
    c.generasi_pertama = "YA";
    c.belum_pernah_beasiswa = "BELUM_PERNAH";
    c.data_origin = "SYNTHETIC";
    c.seed = 42;
    c.status = Status::VALID;
    return c;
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

bool sameCandidate(const Candidate& a, const Candidate& b) {
    return a.id == b.id && a.nama == b.nama && a.wilayah == b.wilayah &&
           a.pendapatan_per_kapita == b.pendapatan_per_kapita &&
           a.tanggungan == b.tanggungan && a.kondisi_rumah == b.kondisi_rumah &&
           a.aset == b.aset && a.bantuan_sosial == b.bantuan_sosial &&
           a.ipk == b.ipk && a.prestasi == b.prestasi && a.kontribusi == b.kontribusi &&
           a.generasi_pertama == b.generasi_pertama &&
           a.belum_pernah_beasiswa == b.belum_pernah_beasiswa &&
           a.data_origin == b.data_origin && a.seed == b.seed &&
           statusToString(a.status) == std::string(statusToString(b.status)) &&
           a.alasan_status == b.alasan_status;
}

bool sameLists(const LinkedList& a, const LinkedList& b) {
    if (a.count() != b.count()) {
        return false;
    }
    const Node* na = a.head();
    const Node* nb = b.head();
    while (na != nullptr && nb != nullptr) {
        if (!sameCandidate(na->data, nb->data)) {
            return false;
        }
        na = na->next;
        nb = nb->next;
    }
    return na == nullptr && nb == nullptr;
}

void testStackBasic(TestState& state) {
    HistoryStack stack;
    check(state, stack.isEmpty(), "stack awal: isEmpty true");
    check(state, !stack.isFull(), "stack awal: isFull false");
    check(state, stack.size() == 0, "stack awal: size 0");

    HistoryEntry out;
    check(state, !stack.pop(out), "pop stack kosong: gagal");
    check(state, !stack.peek(out), "peek stack kosong: gagal");

    HistoryEntry a;
    a.aksi = "ADD";
    a.detail = "Tambah ID 1";
    HistoryEntry b;
    b.aksi = "UPDATE";
    b.detail = "Ubah ID 2";
    b.hasSnapshot = true;
    b.snapshot = makeCandidate(2, "Calon-02");
    HistoryEntry c;
    c.aksi = "DELETE";
    c.detail = "Hapus ID 3";

    check(state, stack.push(a), "push A");
    check(state, stack.push(b), "push B");
    check(state, stack.push(c), "push C");
    check(state, stack.size() == 3, "size setelah 3 push");
    check(state, !stack.isEmpty(), "stack tidak kosong");

    HistoryEntry top;
    check(state, stack.peek(top), "peek berhasil");
    check(state, top.aksi == "DELETE" && top.detail == "Hapus ID 3", "peek melihat top tanpa hapus");
    check(state, stack.size() == 3, "size tetap setelah peek");

    HistoryEntry popped;
    check(state, stack.pop(popped), "pop 1");
    check(state, popped.aksi == "DELETE", "LIFO: pop 1 DELETE");
    check(state, stack.pop(popped), "pop 2");
    check(state, popped.aksi == "UPDATE", "LIFO: pop 2 UPDATE");
    check(state, popped.hasSnapshot && popped.snapshot.id == 2 && popped.snapshot.nama == "Calon-02",
          "snapshot tetap utuh saat pop");
    check(state, stack.pop(popped), "pop 3");
    check(state, popped.aksi == "ADD", "LIFO: pop 3 ADD");
    check(state, stack.isEmpty(), "stack kosong setelah semua pop");
    check(state, !stack.pop(popped), "pop setelah kosong gagal");
}

void testStackOverflow(TestState& state) {
    HistoryStack stack;
    bool allPushed = true;
    for (int i = 0; i < HistoryStack::kCapacity; ++i) {
        HistoryEntry e;
        e.aksi = "ACT";
        e.detail = "Aksi-" + std::to_string(i);
        if (!stack.push(e)) {
            allPushed = false;
            break;
        }
    }
    check(state, allPushed, "push sampai kapasitas penuh");
    check(state, stack.isFull(), "isFull true saat penuh");
    check(state, stack.size() == HistoryStack::kCapacity, "size == kapasitas");

    HistoryEntry extra;
    extra.aksi = "OVER";
    extra.detail = "overflow";
    check(state, !stack.push(extra), "push saat penuh ditolak (overflow)");
    check(state, stack.size() == HistoryStack::kCapacity, "size tidak berubah setelah overflow");

    HistoryEntry top;
    check(state, stack.peek(top) && top.detail == "Aksi-99", "top tetap elemen terakhir sebelum overflow");

    stack.clear();
    check(state, stack.isEmpty() && stack.size() == 0, "clear mengosongkan stack");
}

void testSaveLoadRoundTrip(TestState& state) {
    LinkedList original;
    LoadResult loadResult;
    const bool loaded = loadCandidatesFromCsv("data/dataset_synthetic.csv", original, loadResult);
    check(state, loaded && loadResult.recordsLoaded == 30, "round-trip: load dataset 30 record");

    const std::string roundTripPath = "data/fixtures/roundtrip_tmp.csv";
    SaveResult saveResult;
    const bool saved = saveCandidatesToCsv(roundTripPath, original, saveResult);
    check(state, saved && saveResult.success, "round-trip: save berhasil");
    check(state, saveResult.recordsSaved == 30, "round-trip: 30 record tersimpan");

    LinkedList reloaded;
    LoadResult reloadResult;
    const bool reloadedOk = loadCandidatesFromCsv(roundTripPath, reloaded, reloadResult);
    check(state, reloadedOk && reloadResult.recordsLoaded == 30, "round-trip: load ulang berhasil");
    check(state, sameLists(original, reloaded), "round-trip: isi record identik");
    check(state, idsToString(original) == idsToString(reloaded), "round-trip: urutan ID identik");

    std::remove(roundTripPath.c_str());
}

void testSaveEmptyList(TestState& state) {
    LinkedList empty;
    const std::string path = "data/fixtures/empty_saved_tmp.csv";
    SaveResult saveResult;
    const bool saved = saveCandidatesToCsv(path, empty, saveResult);
    check(state, saved && saveResult.recordsSaved == 0, "save list kosong: file dibuat");

    LinkedList target;
    LoadResult loadResult;
    const bool loaded = loadCandidatesFromCsv(path, target, loadResult);
    check(state, !loaded, "load file hanya header: ditolak (tanpa record)");
    check(state, loadResult.errorLine == 2, "load file hanya header: error line 2");
    std::remove(path.c_str());
}

void testEscapingAndSaveError(TestState& state) {
    LinkedList list;
    Candidate c = makeCandidate(1, "Calon, \"Spesial\"");
    c.wilayah = "REGION_01";
    list.insert(c);

    const std::string path = "data/fixtures/escaped_tmp.csv";
    SaveResult saveResult;
    check(state, saveCandidatesToCsv(path, list, saveResult), "save escaping: berhasil");

    LinkedList loadedList;
    LoadResult loadResult;
    check(state, loadCandidatesFromCsv(path, loadedList, loadResult), "load escaping: berhasil");
    check(state, loadedList.count() == 1, "load escaping: 1 record");
    check(state, loadedList.head() != nullptr && loadedList.head()->data.nama == "Calon, \"Spesial\"",
          "load escaping: nama dengan koma/kutip utuh");
    std::remove(path.c_str());

    SaveResult badSave;
    check(state, !saveCandidatesToCsv("/no/such/dir/out.csv", list, badSave), "save path invalid: gagal");
    check(state, !badSave.success && !badSave.errorMessage.empty(), "save path invalid: pesan error ada");
}

void testLoadErrors(TestState& state) {
    LinkedList target;
    target.insert(makeCandidate(99, "Penjaga"));

    LoadResult r1;
    check(state, !loadCandidatesFromCsv("data/fixtures/tidak_ada.csv", target, r1), "file tidak ada: gagal");
    check(state, target.count() == 1 && target.idExists(99), "file tidak ada: data aktif tidak berubah");

    const std::string emptyPath = "data/fixtures/empty_tmp.csv";
    {
        std::ofstream out(emptyPath);
    }
    LoadResult r2;
    check(state, !loadCandidatesFromCsv(emptyPath, target, r2), "file kosong: gagal");
    check(state, r2.errorLine == 1, "file kosong: error line 1");
    check(state, target.idExists(99), "file kosong: data aktif tidak berubah");
    std::remove(emptyPath.c_str());

    LoadResult r3;
    check(state, !loadCandidatesFromCsv("data/fixtures/malformed_row.csv", target, r3), "malformed: gagal");
    check(state, r3.errorLine == 4, "malformed: error line 4");
    check(state, target.count() == 1 && target.idExists(99), "malformed: data aktif tidak berubah");

    LoadResult r4;
    check(state, !loadCandidatesFromCsv("data/fixtures/duplicate_id.csv", target, r4), "duplikat: gagal");
    check(state, r4.errorLine == 3, "duplikat: error line 3");
    check(state, target.count() == 1 && target.idExists(99), "duplikat: data aktif tidak berubah");

    const std::string badFieldPath = "data/fixtures/bad_field_tmp.csv";
    {
        std::ofstream out(badFieldPath);
        out << "id,nama,wilayah,pendapatan_per_kapita,tanggungan,kondisi_rumah,aset,bantuan_sosial,ipk,prestasi,kontribusi,generasi_pertama,belum_pernah_beasiswa,data_origin,seed\n";
        out << "1,Calon-01,REGION_01,500000,0,PERMANEN_LAYAK,MEMADAI,MENERIMA,3.50,INSTITUSI_PRODI,SEDANG,YA,BELUM_PERNAH,SYNTHETIC\n";
    }
    LoadResult r5;
    check(state, !loadCandidatesFromCsv(badFieldPath, target, r5), "field kurang: gagal");
    check(state, r5.errorLine == 2, "field kurang: error line 2");
    check(state, target.idExists(99), "field kurang: data aktif tidak berubah");
    std::remove(badFieldPath.c_str());
}

void testLoadCorruptRows(TestState& state) {
    LinkedList target;
    target.insert(makeCandidate(99, "Penjaga"));

    const std::string quotePath = "data/fixtures/corrupt_quote_tmp.csv";
    {
        std::ofstream out(quotePath);
        out << "id,nama,wilayah,pendapatan_per_kapita,tanggungan,kondisi_rumah,aset,bantuan_sosial,ipk,prestasi,kontribusi,generasi_pertama,belum_pernah_beasiswa,data_origin,seed\n";
        out << "1,\"Calon-01,REGION_01,500000,0,PERMANEN_LAYAK,MEMADAI,MENERIMA,3.50,INSTITUSI_PRODI,SEDANG,YA,BELUM_PERNAH,SYNTHETIC,42\n";
    }
    LoadResult r1;
    check(state, !loadCandidatesFromCsv(quotePath, target, r1), "kutip rusak: gagal");
    check(state, r1.errorLine == 2, "kutip rusak: error line 2");
    check(state, target.count() == 1 && target.idExists(99), "kutip rusak: data aktif tidak berubah");
    std::remove(quotePath.c_str());

    const std::string categoryPath = "data/fixtures/unknown_category_tmp.csv";
    {
        std::ofstream out(categoryPath);
        out << "id,nama,wilayah,pendapatan_per_kapita,tanggungan,kondisi_rumah,aset,bantuan_sosial,ipk,prestasi,kontribusi,generasi_pertama,belum_pernah_beasiswa,data_origin,seed\n";
        out << "1,Calon-01,REGION_01,500000,0,RUMAH_ASAL,MEMADAI,MENERIMA,3.50,INSTITUSI_PRODI,SEDANG,YA,BELUM_PERNAH,SYNTHETIC,42\n";
    }
    LoadResult r2;
    check(state, !loadCandidatesFromCsv(categoryPath, target, r2), "kategori tak dikenal: gagal");
    check(state, r2.errorLine == 2, "kategori tak dikenal: error line 2");
    check(state, target.count() == 1 && target.idExists(99), "kategori tak dikenal: data aktif tidak berubah");
    std::remove(categoryPath.c_str());
}

void testHistoryScenario(TestState& state) {
    HistoryStack history;
    LinkedList list;
    list.insert(makeCandidate(1, "Calon-01"));
    list.insert(makeCandidate(2, "Calon-02"));

    HistoryEntry e1;
    e1.aksi = "ADD";
    e1.detail = "Menambah ID 3";
    e1.hasSnapshot = true;
    e1.snapshot = makeCandidate(3, "Calon-03");
    check(state, history.push(e1), "history: push ADD");

    list.insert(makeCandidate(3, "Calon-03"));
    HistoryEntry e2;
    e2.aksi = "UPDATE";
    e2.detail = "Mengubah ID 2";
    e2.hasSnapshot = true;
    e2.snapshot = makeCandidate(2, "Calon-02");
    check(state, history.push(e2), "history: push UPDATE");
    Candidate updated = makeCandidate(2, "Calon-02-Revisi");
    list.updateById(2, updated);

    HistoryEntry e3;
    e3.aksi = "DELETE";
    e3.detail = "Menghapus ID 1";
    e3.hasSnapshot = true;
    e3.snapshot = makeCandidate(1, "Calon-01");
    check(state, history.push(e3), "history: push DELETE");
    list.removeById(1);

    check(state, idsToString(list) == "2,3", "history: state sebelum undo");

    HistoryEntry undo;
    check(state, history.pop(undo) && undo.aksi == "DELETE", "undo 1: pop aksi terakhir DELETE");
    check(state, list.insert(undo.snapshot), "undo 1: restore ID 1");
    check(state, idsToString(list) == "1,2,3" || idsToString(list) == "2,3,1", "undo 1: ID 1 kembali");

    check(state, history.pop(undo) && undo.aksi == "UPDATE", "undo 2: pop UPDATE");
    check(state, list.updateById(2, undo.snapshot), "undo 2: restore data ID 2");
    check(state, list.findById(2) != nullptr && list.findById(2)->data.nama == "Calon-02",
          "undo 2: nama ID 2 kembali");

    check(state, history.pop(undo) && undo.aksi == "ADD", "undo 3: pop ADD");
    check(state, list.removeById(undo.snapshot.id), "undo 3: hapus ID yang ditambah");
    check(state, !list.idExists(3), "undo 3: ID 3 tidak ada");
    check(state, history.isEmpty(), "history kosong setelah undo semua");
}

}  // namespace

int main() {
    TestState state;
    testStackBasic(state);
    testStackOverflow(state);
    testSaveLoadRoundTrip(state);
    testSaveEmptyList(state);
    testEscapingAndSaveError(state);
    testLoadErrors(state);
    testLoadCorruptRows(state);
    testHistoryScenario(state);
    std::cout << "\nRingkasan: " << state.passed << " PASS, " << state.failed << " FAIL\n";
    return state.failed == 0 ? 0 : 1;
}

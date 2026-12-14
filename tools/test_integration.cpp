#include "csv_loader.h"
#include "linked_list.h"
#include "m1.h"
#include "m2.h"
#include "menu.h"
#include "ranking.h"
#include "scoring.h"
#include "search.h"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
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

bool nearlyEqual(double a, double b) {
    return std::fabs(a - b) < 1e-9;
}

bool contains(const std::string& text, const std::string& needle) {
    return text.find(needle) != std::string::npos;
}

Candidate makeValidCandidate() {
    Candidate candidate;
    candidate.id = 1;
    candidate.nama = "Calon-01";
    candidate.wilayah = "REGION_01";
    candidate.pendapatan_per_kapita = 1000000;
    candidate.tanggungan = 2;
    candidate.kondisi_rumah = "SEDERHANA_SEMI_PERMANEN";
    candidate.aset = "TERBATAS";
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

bool loadDataset(LinkedList& list) {
    LoadResult result;
    return loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result) &&
           result.recordsLoaded == 30;
}

bool hasId(const std::vector<Candidate>& candidates, int id) {
    for (const Candidate& candidate : candidates) {
        if (candidate.id == id) {
            return true;
        }
    }
    return false;
}

std::string runMenu(const std::string& input, const std::string& datasetPath) {
    std::istringstream in(input);
    std::ostringstream out;
    runApplication(in, out, datasetPath);
    return out.str();
}

void testFormulaAndWeights(TestState& state) {
    check(state, nearlyEqual(kFinalWeightE + kFinalWeightP + kFinalWeightR, 1.0),
          "bobot final berjumlah 100%");
    check(state, nearlyEqual(calculateFinalScore(80.0, 90.0, 70.0), 81.0),
          "S manual = 81.00");
    check(state, nearlyEqual(calculateFinalScore(100.0, 100.0, 100.0), 100.0),
          "S maksimum = 100");
    check(state, nearlyEqual(calculateFinalScore(0.0, 0.0, 0.0), 0.0),
          "S minimum = 0");
}

void testClassification(TestState& state) {
    Candidate candidate = makeValidCandidate();
    std::string alasan;
    check(state, classifyCandidate(candidate, alasan) == Status::VALID && alasan.empty(),
          "klasifikasi: record valid");

    candidate = makeValidCandidate();
    candidate.nama.clear();
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE &&
                     contains(alasan, "Nama"),
          "klasifikasi: nama kosong incomplete");

    candidate = makeValidCandidate();
    candidate.wilayah.clear();
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE &&
                     contains(alasan, "Wilayah"),
          "klasifikasi: wilayah kosong incomplete");

    candidate = makeValidCandidate();
    candidate.pendapatan_per_kapita = -1;
    check(state, classifyCandidate(candidate, alasan) == Status::INVALID &&
                     contains(alasan, "Pendapatan"),
          "klasifikasi: pendapatan negatif invalid");

    candidate = makeValidCandidate();
    candidate.ipk = 4.1;
    check(state, classifyCandidate(candidate, alasan) == Status::INVALID,
          "klasifikasi: IPK di luar 0..4 invalid");

    candidate = makeValidCandidate();
    candidate.prestasi = "LAINNYA";
    check(state, classifyCandidate(candidate, alasan) == Status::INVALID,
          "klasifikasi: prestasi tak dikenal invalid");

    candidate = makeValidCandidate();
    candidate.kondisi_rumah.clear();
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE,
          "klasifikasi: kondisi rumah kosong incomplete");

    candidate = makeValidCandidate();
    candidate.bantuan_sosial = "TIDAK_DIKETAHUI";
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE,
          "klasifikasi: bantuan tidak diketahui incomplete");

    candidate = makeValidCandidate();
    candidate.bantuan_sosial.clear();
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE &&
                     contains(alasan, "Bantuan sosial kosong"),
          "klasifikasi: bantuan kosong incomplete");

    candidate = makeValidCandidate();
    candidate.generasi_pertama = "TIDAK_DIKETAHUI";
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE,
          "klasifikasi: generasi tidak diketahui incomplete");

    candidate = makeValidCandidate();
    candidate.generasi_pertama.clear();
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE,
          "klasifikasi: generasi kosong incomplete");

    candidate = makeValidCandidate();
    candidate.belum_pernah_beasiswa = "TIDAK_DIKETAHUI";
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE,
          "klasifikasi: riwayat beasiswa tidak diketahui incomplete");

    candidate = makeValidCandidate();
    candidate.belum_pernah_beasiswa.clear();
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE,
          "klasifikasi: riwayat beasiswa kosong incomplete");

    candidate = makeValidCandidate();
    candidate.data_origin.clear();
    check(state, classifyCandidate(candidate, alasan) == Status::DATA_INCOMPLETE,
          "klasifikasi: asal data kosong incomplete");

    candidate = makeValidCandidate();
    candidate.data_origin = "REAL";
    check(state, classifyCandidate(candidate, alasan) == Status::INVALID &&
                     contains(alasan, "SYNTHETIC"),
          "klasifikasi: data non-synthetic invalid");

    candidate = makeValidCandidate();
    candidate.nama.clear();
    candidate.pendapatan_per_kapita = -5;
    check(state, classifyCandidate(candidate, alasan) == Status::INVALID,
          "klasifikasi: INVALID mengalahkan DATA_INCOMPLETE");
}

void testComputeDataset(TestState& state) {
    LinkedList list;
    check(state, loadDataset(list), "dataset: load 30 record");

    const ScoreSummary summary = computeScores(list);
    check(state, summary.total == 30 && summary.valid == 30 && summary.incomplete == 0 &&
                     summary.invalid == 0,
          "dataset: seluruh 30 record VALID");

    const WilayahTable table = buildWilayahTable(list);
    bool allFinite = true;
    bool allInRange = true;
    bool finalConsistent = true;
    bool moduleConsistent = true;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        if (!std::isfinite(candidate.skor_E) || !std::isfinite(candidate.skor_P) ||
            !std::isfinite(candidate.skor_R) || !std::isfinite(candidate.skor_akhir)) {
            allFinite = false;
        }
        if (candidate.skor_E < 0.0 - 1e-9 || candidate.skor_E > 100.0 + 1e-9 ||
            candidate.skor_P < 0.0 - 1e-9 || candidate.skor_P > 100.0 + 1e-9 ||
            candidate.skor_R < 0.0 - 1e-9 || candidate.skor_R > 100.0 + 1e-9 ||
            candidate.skor_akhir < 0.0 - 1e-9 || candidate.skor_akhir > 100.0 + 1e-9) {
            allInRange = false;
        }
        if (!nearlyEqual(candidate.skor_akhir,
                         calculateFinalScore(candidate.skor_E, candidate.skor_P,
                                             candidate.skor_R))) {
            finalConsistent = false;
        }

        const M1Result m1 = calculateM1(candidate);
        const PResult p = calculateP(candidate);
        const RResult r = calculateR(candidate, table);
        if (!nearlyEqual(m1.skor_E, candidate.skor_E) ||
            !nearlyEqual(p.skor_P, candidate.skor_P) ||
            !nearlyEqual(r.skor_R, candidate.skor_R)) {
            moduleConsistent = false;
        }
    }
    check(state, allFinite, "dataset: semua skor E/P/R/S finite");
    check(state, allInRange, "dataset: semua skor berada pada 0..100");
    check(state, finalConsistent, "dataset: S = 0.50E + 0.30P + 0.20R");
    check(state, moduleConsistent, "dataset: skor modul konsisten dengan M1/M2");

    double firstScore = 0.0;
    const Node* first = list.head();
    if (first != nullptr) {
        firstScore = first->data.skor_akhir;
    }
    computeScores(list);
    check(state, first != nullptr && nearlyEqual(firstScore, first->data.skor_akhir),
          "dataset: hitung skor idempoten");

    const std::vector<Candidate> ranking = buildRanking(list);
    check(state, ranking.size() == 30, "ranking: memuat 30 record VALID");
    bool sorted = true;
    for (std::size_t i = 0; i + 1 < ranking.size(); ++i) {
        if (morePriority(ranking[i + 1], ranking[i])) {
            sorted = false;
        }
    }
    check(state, sorted, "ranking: urutan selection sort tidak menurun");

    std::ostringstream out;
    displayRanking(ranking, out);
    check(state, contains(out.str(), "Peringkat | ID | Nama") &&
                     contains(out.str(), " | E | P | R | S"),
          "ranking: menampilkan urutan dan komponen E/P/R/S");
}

void testNonValidExcluded(TestState& state) {
    LinkedList list;
    check(state, loadDataset(list), "non-valid: dataset awal 30 record");

    Candidate incomplete = makeValidCandidate();
    incomplete.id = 31;
    incomplete.nama = "Incomplete-31";
    incomplete.wilayah = "REGION_06";
    incomplete.bantuan_sosial = "TIDAK_DIKETAHUI";
    resetScores(incomplete);
    check(state, list.insert(incomplete), "non-valid: sisip record incomplete");

    Candidate invalid = makeValidCandidate();
    invalid.id = 32;
    invalid.nama = "Invalid-32";
    invalid.wilayah = "REGION_06";
    invalid.pendapatan_per_kapita = -1;
    resetScores(invalid);
    check(state, list.insert(invalid), "non-valid: sisip record invalid");

    const ScoreSummary summary = computeScores(list);
    check(state, summary.total == 32 && summary.valid == 30 && summary.incomplete == 1 &&
                     summary.invalid == 1,
          "non-valid: ringkasan status tepat");

    Candidate emptyField = makeValidCandidate();
    emptyField.id = 33;
    emptyField.nama = "Empty-33";
    emptyField.wilayah = "REGION_06";
    emptyField.bantuan_sosial.clear();
    resetScores(emptyField);
    check(state, list.insert(emptyField), "non-valid: sisip record bantuan kosong");

    const ScoreSummary emptySummary = computeScores(list);
    check(state, emptySummary.total == 33 && emptySummary.valid == 30 &&
                     emptySummary.incomplete == 2 && emptySummary.invalid == 1,
          "non-valid: ringkasan tetap tepat setelah field kosong");

    const Node* incompleteNode = list.findById(31);
    const Node* invalidNode = list.findById(32);
    const Node* emptyNode = list.findById(33);
    check(state, incompleteNode != nullptr && incompleteNode->data.status == Status::DATA_INCOMPLETE,
          "non-valid: status incomplete");
    check(state, incompleteNode != nullptr && std::isnan(incompleteNode->data.skor_akhir),
          "non-valid: skor akhir incomplete NaN");
    check(state, incompleteNode != nullptr && !incompleteNode->data.alasan_status.empty(),
          "non-valid: alasan incomplete tersedia");

    check(state, invalidNode != nullptr && invalidNode->data.status == Status::INVALID,
          "non-valid: status invalid");
    check(state, invalidNode != nullptr && std::isnan(invalidNode->data.skor_akhir),
          "non-valid: skor akhir invalid NaN");
    check(state, invalidNode != nullptr && !invalidNode->data.alasan_status.empty(),
          "non-valid: alasan invalid tersedia");
    check(state, emptyNode != nullptr && emptyNode->data.status == Status::DATA_INCOMPLETE,
          "non-valid: bantuan kosong incomplete");
    check(state, emptyNode != nullptr && std::isnan(emptyNode->data.skor_akhir),
          "non-valid: bantuan kosong tidak diberi skor 0");

    const std::vector<Candidate> ranking = buildRanking(list);
    check(state, ranking.size() == 30, "non-valid: ranking hanya 30 record VALID");
    check(state, !hasId(ranking, 31) && !hasId(ranking, 32) && !hasId(ranking, 33),
          "non-valid: record incomplete/invalid tidak masuk ranking");

    std::ostringstream out;
    displayExcluded(list, out);
    check(state, contains(out.str(), "DATA_INCOMPLETE") && contains(out.str(), "INVALID") &&
                     contains(out.str(), "Bantuan sosial tidak diketahui") &&
                     contains(out.str(), "Bantuan sosial kosong") &&
                     contains(out.str(), "Pendapatan negatif"),
          "non-valid: alasan record di luar ranking ditampilkan");
}

void testMenuBasic(TestState& state) {
    const std::string savePath = "/tmp/opencode/stage08_menu.csv";
    std::remove(savePath.c_str());

    const std::string input =
        "1\n"
        "5\n"
        "6\n"
        "7\n1\n1\n"
        "7\n2\nREGION_01\n"
        "8\n"
        "9\n" + savePath + "\n"
        "10\n" + savePath + "\n"
        "11\n";
    const std::string output = runMenu(input, "data/dataset_synthetic.csv");

    check(state, contains(output, "Dataset awal dimuat: 30 record"),
          "menu: dataset awal dimuat");
    check(state, contains(output, "Hitung skor selesai") && contains(output, "VALID=30"),
          "menu: hitung skor 30 record");
    check(state, contains(output, "Peringkat | ID | Nama"),
          "menu: ranking ditampilkan");
    check(state, contains(output, "Hasil pencarian: 1 record"),
          "menu: pencarian ID ditemukan");
    check(state, contains(output, "REGION_01") && contains(output, "Hasil pencarian:"),
          "menu: pencarian wilayah ditemukan");
    check(state, contains(output, "Riwayat (lama -> baru)"),
          "menu: riwayat ditampilkan");
    check(state, contains(output, "CSV berhasil disimpan"),
          "menu: simpan CSV berhasil");
    check(state, contains(output, "CSV berhasil dimuat: 30 record"),
          "menu: muat CSV berhasil");
    check(state, contains(output, "Keluar."), "menu: keluar bersih");

    LinkedList saved;
    LoadResult savedResult;
    check(state, loadCandidatesFromCsv(savePath, saved, savedResult) &&
                     savedResult.recordsLoaded == 30,
          "menu: file tersimpan tetap dapat dimuat");
    check(state, saved.count() == 30, "menu: file tersimpan berisi 30 record");
    std::remove(savePath.c_str());
}

void testMenuCrudUndo(TestState& state) {
    const std::string input =
        "2\n"
        "31\nCalon-31\nREGION_01\n500000\n6\nTIDAK_LAYAK_DARURAT\nTIDAK_ADA\n"
        "MENERIMA\n3.90\nPROVINSI\nTINGGI\nYA\nBELUM_PERNAH\n"
        "7\n1\n31\n"
        "6\n"
        "3\n31\nCalon-31-Edit\nREGION_02\n600000\n4\nSEDERHANA_SEMI_PERMANEN\n"
        "TERBATAS\nTIDAK_MENERIMA\n3.70\nUNIVERSITAS_KABUPATEN\nSEDANG\nTIDAK\nPERNAH\n"
        "7\n1\n31\n"
        "4\n31\ny\n"
        "7\n1\n31\n"
        "8\ny\n"
        "7\n1\n31\n"
        "11\n";
    const std::string output = runMenu(input, "data/dataset_synthetic.csv");

    check(state, contains(output, "Record ditambahkan."), "menu CRUD: tambah berhasil");
    check(state, contains(output, "| 31 | Calon-31 |"),
          "menu CRUD: record baru masuk ranking");
    check(state, contains(output, "Record diubah."), "menu CRUD: ubah berhasil");
    check(state, contains(output, "ID 31 | Calon-31-Edit"),
          "menu CRUD: hasil edit terlihat saat pencarian");
    check(state, contains(output, "Record dihapus."), "menu CRUD: hapus berhasil");
    check(state, contains(output, "Hasil pencarian kosong."),
          "menu CRUD: record terhapus tidak ditemukan");
    check(state, contains(output, "Penghapusan dibatalkan."),
          "menu CRUD: undo penghapusan berhasil");
    check(state, contains(output, "ID 31 | Calon-31-Edit"),
          "menu CRUD: record kembali setelah undo");
}

void testMenuValidationAndEmpty(TestState& state) {
    const std::string invalidOutput = runMenu(
        "abc\n"
        "\n"
        "99\n"
        "7\n3\n"
        "1\n"
        "11\n",
        "data/dataset_synthetic.csv");
    check(state, contains(invalidOutput, "Input harus berupa angka."),
          "validasi: menu nonangka ditolak");
    check(state, contains(invalidOutput, "Input tidak boleh kosong."),
          "validasi: input kosong ditolak");
    check(state, contains(invalidOutput, "Pilihan di luar menu."),
          "validasi: pilihan di luar menu ditolak");
    check(state, contains(invalidOutput, "Pilihan pencarian tidak valid."),
          "validasi: mode pencarian di luar menu ditolak");
    check(state, contains(invalidOutput, "ID | Nama | Wilayah"),
          "validasi: menu tetap berjalan setelah input salah");

    const std::string eofOutput = runMenu("", "data/dataset_synthetic.csv");
    check(state, contains(eofOutput, "EOF terdeteksi"),
          "validasi: EOF keluar tanpa infinite loop");

    const std::string missingPath = "/tmp/opencode/stage08_missing.csv";
    std::remove(missingPath.c_str());
    const std::string emptyOutput = runMenu(
        "1\n"
        "5\n"
        "6\n"
        "7\n"
        "10\n" + missingPath + "\n"
        "11\n",
        missingPath);
    check(state, contains(emptyOutput, "Aplikasi berjalan dengan list kosong."),
          "list kosong: aplikasi tetap berjalan");
    check(state, contains(emptyOutput, "List kosong."),
          "list kosong: tampil tidak crash");
    check(state, contains(emptyOutput, "Hitung skor selesai: total=0"),
          "list kosong: hitung skor total 0");
    check(state, contains(emptyOutput, "Ranking kosong"),
          "list kosong: ranking tidak crash");
    check(state, contains(emptyOutput, "Gagal memuat baris 0"),
          "list kosong: muat file tidak ada gagal dengan pesan");

    const std::string failedLoadOutput = runMenu(
        "10\n" + missingPath + "\n"
        "7\n1\n30\n"
        "11\n",
        "data/dataset_synthetic.csv");
    check(state, contains(failedLoadOutput, "Gagal memuat baris 0"),
          "muat gagal: pesan kesalahan ditampilkan");
    check(state, contains(failedLoadOutput, "Calon-30"),
          "muat gagal: dataset lama tetap utuh");
}

}  // namespace

int main() {
    TestState state;
    testFormulaAndWeights(state);
    testClassification(state);
    testComputeDataset(state);
    testNonValidExcluded(state);
    testMenuBasic(state);
    testMenuCrudUndo(state);
    testMenuValidationAndEmpty(state);
    std::cout << "\nRingkasan: " << state.passed << " PASS, " << state.failed << " FAIL\n";
    return state.failed == 0 ? 0 : 1;
}

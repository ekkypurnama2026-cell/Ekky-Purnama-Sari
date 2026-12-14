#include "csv_loader.h"
#include "linked_list.h"
#include "m2.h"

#include <cmath>
#include <iostream>
#include <string>
#include <utility>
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

Candidate makeCandidate(int id, const std::string& wilayah) {
    Candidate candidate = makeValidCandidate();
    candidate.id = id;
    candidate.nama = "Calon-" + std::to_string(id);
    candidate.wilayah = wilayah;
    return candidate;
}

LinkedList makeRegionList(const std::vector<std::pair<std::string, int>>& spec) {
    LinkedList list;
    int id = 1;
    for (std::size_t i = 0; i < spec.size(); ++i) {
        for (int j = 0; j < spec[i].second; ++j) {
            list.insert(makeCandidate(id, spec[i].first));
            ++id;
        }
    }
    return list;
}

double regionScore(const WilayahTable& table, const std::string& wilayah) {
    WilayahScore entry;
    if (!table.find(wilayah, entry)) {
        return std::nan("");
    }
    return entry.skor;
}

int regionFrequency(const WilayahTable& table, const std::string& wilayah) {
    WilayahScore entry;
    if (!table.find(wilayah, entry)) {
        return -1;
    }
    return entry.frekuensi;
}

void testWilayahQuantileLevels(TestState& state) {
    const int totals[] = {1, 2, 3, 4, 5, 6, 7};
    const std::vector<std::vector<double>> expected = {
        {50.0},
        {100.0, 0.0},
        {100.0, 50.0, 0.0},
        {100.0, 50.0, 50.0, 0.0},
        {100.0, 50.0, 50.0, 50.0, 0.0},
        {100.0, 100.0, 50.0, 50.0, 0.0, 0.0},
        {100.0, 100.0, 50.0, 50.0, 50.0, 0.0, 0.0}
    };

    for (std::size_t c = 0; c < expected.size(); ++c) {
        for (std::size_t i = 0; i < expected[c].size(); ++i) {
            const double actual = wilayahScoreForLevel(totals[c], static_cast<int>(i));
            const std::string name = "kuantil " + std::to_string(totals[c]) +
                                     " level, indeks " + std::to_string(i);
            check(state, nearlyEqual(actual, expected[c][i]), name);
        }
    }

    check(state, std::isnan(wilayahScoreForLevel(0, 0)), "kuantil 0 level = NaN");
    check(state, std::isnan(wilayahScoreForLevel(3, -1)), "kuantil indeks negatif = NaN");
    check(state, std::isnan(wilayahScoreForLevel(3, 3)), "kuantil indeks di luar = NaN");
}

void testWilayahTable(TestState& state) {
    const WilayahTable oneLevel = buildWilayahTable(
        makeRegionList({{"A", 1}, {"B", 1}, {"C", 1}}));
    check(state, oneLevel.entries.size() == 3, "tabel: satu level frekuensi memuat 3 wilayah");
    check(state, nearlyEqual(regionScore(oneLevel, "A"), 50.0), "tabel: satu level A = 50");
    check(state, nearlyEqual(regionScore(oneLevel, "B"), 50.0), "tabel: satu level B = 50");
    check(state, nearlyEqual(regionScore(oneLevel, "C"), 50.0), "tabel: satu level C = 50");
    check(state, regionFrequency(oneLevel, "A") == 1, "tabel: frekuensi A = 1");

    const WilayahTable twoLevels = buildWilayahTable(
        makeRegionList({{"A", 1}, {"B", 3}}));
    check(state, nearlyEqual(regionScore(twoLevels, "A"), 100.0), "tabel: dua level terendah = 100");
    check(state, nearlyEqual(regionScore(twoLevels, "B"), 0.0), "tabel: dua level tertinggi = 0");

    const WilayahTable threeLevels = buildWilayahTable(
        makeRegionList({{"A", 1}, {"B", 2}, {"C", 3}}));
    check(state, nearlyEqual(regionScore(threeLevels, "A"), 100.0), "tabel: tiga level A = 100");
    check(state, nearlyEqual(regionScore(threeLevels, "B"), 50.0), "tabel: tiga level B = 50");
    check(state, nearlyEqual(regionScore(threeLevels, "C"), 0.0), "tabel: tiga level C = 0");

    const WilayahTable fourLevels = buildWilayahTable(
        makeRegionList({{"A", 1}, {"B", 2}, {"C", 3}, {"D", 4}}));
    check(state, nearlyEqual(regionScore(fourLevels, "A"), 100.0), "tabel: empat level A = 100");
    check(state, nearlyEqual(regionScore(fourLevels, "B"), 50.0), "tabel: empat level B = 50");
    check(state, nearlyEqual(regionScore(fourLevels, "C"), 50.0), "tabel: empat level C = 50");
    check(state, nearlyEqual(regionScore(fourLevels, "D"), 0.0), "tabel: empat level D = 0");

    const WilayahTable sixLevels = buildWilayahTable(
        makeRegionList({{"F2", 2}, {"F3", 3}, {"F4", 4}, {"F5", 5}, {"F7", 7}, {"F9", 9}}));
    check(state, nearlyEqual(regionScore(sixLevels, "F2"), 100.0), "tabel: enam level F2 = 100");
    check(state, nearlyEqual(regionScore(sixLevels, "F3"), 100.0), "tabel: enam level F3 = 100");
    check(state, nearlyEqual(regionScore(sixLevels, "F4"), 50.0), "tabel: enam level F4 = 50");
    check(state, nearlyEqual(regionScore(sixLevels, "F5"), 50.0), "tabel: enam level F5 = 50");
    check(state, nearlyEqual(regionScore(sixLevels, "F7"), 0.0), "tabel: enam level F7 = 0");
    check(state, nearlyEqual(regionScore(sixLevels, "F9"), 0.0), "tabel: enam level F9 = 0");

    const WilayahTable ties = buildWilayahTable(
        makeRegionList({{"A", 2}, {"B", 2}, {"C", 5}}));
    check(state, nearlyEqual(regionScore(ties, "A"), regionScore(ties, "B")),
          "tabel: frekuensi sama mendapat skor sama");
    check(state, nearlyEqual(regionScore(ties, "A"), 100.0), "tabel: tie frekuensi terendah = 100");
    check(state, nearlyEqual(regionScore(ties, "C"), 0.0), "tabel: tie frekuensi tertinggi = 0");

    const WilayahTable withEmpty = buildWilayahTable(
        makeRegionList({{"A", 1}, {"", 1}, {"B", 1}}));
    check(state, withEmpty.entries.size() == 2, "tabel: wilayah kosong tidak dihitung");
    WilayahScore missing;
    check(state, !withEmpty.find("", missing), "tabel: wilayah kosong tidak ditemukan");
    check(state, nearlyEqual(regionScore(withEmpty, "A"), 50.0), "tabel: wilayah valid tetap dihitung");

    const WilayahTable forward = buildWilayahTable(
        makeRegionList({{"A", 1}, {"B", 2}, {"C", 3}}));
    const WilayahTable reverse = buildWilayahTable(
        makeRegionList({{"C", 3}, {"B", 2}, {"A", 1}}));
    check(state, nearlyEqual(regionScore(forward, "A"), regionScore(reverse, "A")) &&
                     nearlyEqual(regionScore(forward, "B"), regionScore(reverse, "B")) &&
                     nearlyEqual(regionScore(forward, "C"), regionScore(reverse, "C")),
          "tabel: urutan wilayah tidak mengubah skor");
}

void testIpk(TestState& state) {
    check(state, nearlyEqual(scoreIpk(0.0).score, 0.0), "IPK 0 = 0");
    check(state, nearlyEqual(scoreIpk(2.0).score, 50.0), "IPK 2 = 50");
    check(state, nearlyEqual(scoreIpk(3.5).score, 87.5), "IPK 3.5 = 87.5");
    check(state, nearlyEqual(scoreIpk(4.0).score, 100.0), "IPK 4 = 100");
    check(state, scoreIpk(4.0).status == Status::VALID, "IPK 4 valid");
    check(state, scoreIpk(-0.1).status == Status::INVALID, "IPK negatif invalid");
    check(state, scoreIpk(4.1).status == Status::INVALID, "IPK > 4 invalid");
    check(state, scoreIpk(std::nan("")).status == Status::INVALID, "IPK NaN invalid");
}

void testPrestasi(TestState& state) {
    check(state, nearlyEqual(scorePrestasi("TIDAK_ADA").score, 0.0), "prestasi tidak ada = 0");
    check(state, nearlyEqual(scorePrestasi("INSTITUSI_PRODI").score, 25.0), "prestasi institusi = 25");
    check(state, nearlyEqual(scorePrestasi("UNIVERSITAS_KABUPATEN").score, 50.0),
          "prestasi universitas = 50");
    check(state, nearlyEqual(scorePrestasi("PROVINSI").score, 75.0), "prestasi provinsi = 75");
    check(state, nearlyEqual(scorePrestasi("NASIONAL_INTERNASIONAL").score, 100.0),
          "prestasi nasional = 100");
    check(state, scorePrestasi("").status == Status::DATA_INCOMPLETE, "prestasi kosong incomplete");
    check(state, scorePrestasi("LAINNYA").status == Status::INVALID, "prestasi tak dikenal invalid");
}

void testKontribusi(TestState& state) {
    check(state, nearlyEqual(scoreKontribusi("RENDAH").score, 0.0), "kontribusi rendah = 0");
    check(state, nearlyEqual(scoreKontribusi("SEDANG").score, 50.0), "kontribusi sedang = 50");
    check(state, nearlyEqual(scoreKontribusi("TINGGI").score, 100.0), "kontribusi tinggi = 100");
    check(state, scoreKontribusi("").status == Status::DATA_INCOMPLETE, "kontribusi kosong incomplete");
    check(state, scoreKontribusi("LAINNYA").status == Status::INVALID, "kontribusi tak dikenal invalid");
}

void testPCalculation(TestState& state) {
    Candidate candidate = makeValidCandidate();
    candidate.ipk = 3.5;
    candidate.prestasi = "INSTITUSI_PRODI";
    candidate.kontribusi = "SEDANG";
    PResult result = calculateP(candidate);
    check(state, result.status == Status::VALID, "P manual valid");
    check(state, nearlyEqual(result.skor_ipk, 87.5), "P manual skor IPK = 87.5");
    check(state, nearlyEqual(result.skor_prestasi, 25.0), "P manual skor prestasi = 25");
    check(state, nearlyEqual(result.skor_kontribusi, 50.0), "P manual skor kontribusi = 50");
    check(state, nearlyEqual(result.skor_P, 55.0), "P manual = 55.0");

    candidate.ipk = 0.0;
    candidate.prestasi = "TIDAK_ADA";
    candidate.kontribusi = "RENDAH";
    result = calculateP(candidate);
    check(state, nearlyEqual(result.skor_P, 0.0), "P minimum = 0");

    candidate.ipk = 4.0;
    candidate.prestasi = "NASIONAL_INTERNASIONAL";
    candidate.kontribusi = "TINGGI";
    result = calculateP(candidate);
    check(state, nearlyEqual(result.skor_P, 100.0), "P maksimum = 100");

    candidate.ipk = 4.5;
    candidate.prestasi = "";
    candidate.kontribusi = "SEDANG";
    result = calculateP(candidate);
    check(state, result.status == Status::INVALID, "P: INVALID mengalahkan DATA_INCOMPLETE");
    check(state, std::isnan(result.skor_P) && std::isnan(result.skor_ipk) &&
                     std::isnan(result.skor_prestasi) && std::isnan(result.skor_kontribusi),
          "P non-valid: semua skor NaN");

    candidate = makeValidCandidate();
    candidate.prestasi = "";
    result = calculateP(candidate);
    check(state, result.status == Status::DATA_INCOMPLETE, "P: prestasi kosong incomplete");
    check(state, std::isnan(result.skor_P), "P incomplete: skor NaN");

    candidate = makeValidCandidate();
    candidate.ipk = 3.5;
    std::string alasan;
    check(state, applyP(candidate, alasan), "applyP valid mengembalikan true");
    check(state, nearlyEqual(candidate.skor_P, 55.0), "applyP menulis skor P");
    check(state, candidate.status == Status::VALID, "applyP tidak mengubah status valid");

    candidate = makeValidCandidate();
    candidate.ipk = -1.0;
    check(state, !applyP(candidate, alasan), "applyP invalid mengembalikan false");
    check(state, candidate.status == Status::INVALID, "applyP menandai INVALID");
    check(state, !candidate.alasan_status.empty(), "applyP menulis alasan status");

    candidate = makeValidCandidate();
    candidate.status = Status::INVALID;
    candidate.prestasi = "";
    check(state, !applyP(candidate, alasan), "applyP incomplete pada record invalid mengembalikan false");
    check(state, candidate.status == Status::INVALID, "applyP tidak menurunkan INVALID menjadi incomplete");
}

void testGenerasi(TestState& state) {
    check(state, nearlyEqual(scoreGenerasiPertama("YA").score, 100.0), "generasi YA = 100");
    check(state, nearlyEqual(scoreGenerasiPertama("TIDAK").score, 0.0), "generasi TIDAK = 0");
    check(state, scoreGenerasiPertama("TIDAK_DIKETAHUI").status == Status::DATA_INCOMPLETE,
          "generasi tidak diketahui incomplete");
    check(state, scoreGenerasiPertama("").status == Status::DATA_INCOMPLETE, "generasi kosong incomplete");
    check(state, scoreGenerasiPertama("LAINNYA").status == Status::INVALID, "generasi tak dikenal invalid");
}

void testBelum(TestState& state) {
    check(state, nearlyEqual(scoreBelumPernahBeasiswa("BELUM_PERNAH").score, 100.0),
          "belum pernah = 100");
    check(state, nearlyEqual(scoreBelumPernahBeasiswa("PERNAH").score, 0.0), "pernah = 0");
    check(state, scoreBelumPernahBeasiswa("TIDAK_DIKETAHUI").status == Status::DATA_INCOMPLETE,
          "riwayat tidak diketahui incomplete");
    check(state, scoreBelumPernahBeasiswa("").status == Status::DATA_INCOMPLETE,
          "riwayat kosong incomplete");
    check(state, scoreBelumPernahBeasiswa("LAINNYA").status == Status::INVALID,
          "riwayat tak dikenal invalid");
}

void testRCalculation(TestState& state) {
    const WilayahTable table = buildWilayahTable(
        makeRegionList({{"A", 1}, {"B", 2}, {"C", 3}}));

    Candidate candidate = makeValidCandidate();
    candidate.wilayah = "B";
    candidate.generasi_pertama = "YA";
    candidate.belum_pernah_beasiswa = "BELUM_PERNAH";
    RResult result = calculateR(candidate, table);
    check(state, result.status == Status::VALID, "R manual valid");
    check(state, nearlyEqual(result.skor_wilayah, 50.0), "R manual skor wilayah = 50");
    check(state, nearlyEqual(result.skor_generasi, 100.0), "R manual skor generasi = 100");
    check(state, nearlyEqual(result.skor_belum_pernah, 100.0), "R manual skor belum = 100");
    check(state, nearlyEqual(result.skor_R, 80.0), "R manual = 80.0");
    check(state, result.frekuensi_wilayah == 2, "R manual frekuensi wilayah = 2");

    candidate.wilayah = "C";
    candidate.generasi_pertama = "TIDAK";
    candidate.belum_pernah_beasiswa = "PERNAH";
    result = calculateR(candidate, table);
    check(state, nearlyEqual(result.skor_R, 0.0), "R minimum = 0");

    candidate.wilayah = "A";
    candidate.generasi_pertama = "YA";
    candidate.belum_pernah_beasiswa = "BELUM_PERNAH";
    result = calculateR(candidate, table);
    check(state, nearlyEqual(result.skor_R, 100.0), "R maksimum = 100");

    candidate = makeValidCandidate();
    candidate.wilayah = "";
    result = calculateR(candidate, table);
    check(state, result.status == Status::DATA_INCOMPLETE, "R: wilayah kosong incomplete");
    check(state, std::isnan(result.skor_R), "R incomplete: skor NaN");

    candidate = makeValidCandidate();
    candidate.wilayah = "REGION_X";
    result = calculateR(candidate, table);
    check(state, result.status == Status::INVALID, "R: wilayah di luar tabel invalid");

    candidate = makeValidCandidate();
    candidate.wilayah = "B";
    candidate.generasi_pertama = "TIDAK_DIKETAHUI";
    result = calculateR(candidate, table);
    check(state, result.status == Status::DATA_INCOMPLETE, "R: generasi tidak diketahui incomplete");
    check(state, std::isnan(result.skor_R), "R generasi incomplete: skor NaN");

    candidate = makeValidCandidate();
    candidate.wilayah = "";
    candidate.generasi_pertama = "LAINNYA";
    result = calculateR(candidate, table);
    check(state, result.status == Status::INVALID, "R: INVALID mengalahkan DATA_INCOMPLETE");

    candidate = makeValidCandidate();
    candidate.wilayah = "B";
    std::string alasan;
    check(state, applyR(candidate, table, alasan), "applyR valid mengembalikan true");
    check(state, nearlyEqual(candidate.skor_R, 80.0), "applyR menulis skor R");
    check(state, candidate.frekuensi_wilayah == 2, "applyR menulis frekuensi wilayah");

    candidate = makeValidCandidate();
    candidate.wilayah = "";
    check(state, !applyR(candidate, table, alasan), "applyR incomplete mengembalikan false");
    check(state, candidate.status == Status::DATA_INCOMPLETE, "applyR menandai incomplete");

    candidate = makeValidCandidate();
    candidate.status = Status::INVALID;
    candidate.wilayah = "";
    check(state, !applyR(candidate, table, alasan), "applyR incomplete pada record invalid mengembalikan false");
    check(state, candidate.status == Status::INVALID, "applyR tidak menurunkan INVALID");
}

void testDatasetIntegration(TestState& state) {
    LinkedList list;
    LoadResult loadResult;
    const bool loaded = loadCandidatesFromCsv("data/dataset_synthetic.csv", list, loadResult);
    check(state, loaded && list.count() == 30, "dataset: load 30 record");

    const WilayahTable table = buildWilayahTable(list);
    check(state, table.entries.size() == 6, "dataset: enam wilayah unik");

    check(state, regionFrequency(table, "REGION_01") == 9 &&
                     nearlyEqual(regionScore(table, "REGION_01"), 0.0),
          "dataset: REGION_01 frekuensi 9 skor 0");
    check(state, regionFrequency(table, "REGION_02") == 7 &&
                     nearlyEqual(regionScore(table, "REGION_02"), 0.0),
          "dataset: REGION_02 frekuensi 7 skor 0");
    check(state, regionFrequency(table, "REGION_03") == 5 &&
                     nearlyEqual(regionScore(table, "REGION_03"), 50.0),
          "dataset: REGION_03 frekuensi 5 skor 50");
    check(state, regionFrequency(table, "REGION_04") == 4 &&
                     nearlyEqual(regionScore(table, "REGION_04"), 50.0),
          "dataset: REGION_04 frekuensi 4 skor 50");
    check(state, regionFrequency(table, "REGION_05") == 3 &&
                     nearlyEqual(regionScore(table, "REGION_05"), 100.0),
          "dataset: REGION_05 frekuensi 3 skor 100");
    check(state, regionFrequency(table, "REGION_06") == 2 &&
                     nearlyEqual(regionScore(table, "REGION_06"), 100.0),
          "dataset: REGION_06 frekuensi 2 skor 100");

    bool allValid = true;
    bool allInRange = true;
    bool pConsistent = true;
    bool rConsistent = true;
    int validP = 0;
    int validR = 0;
    const Node* node = list.head();
    while (node != nullptr) {
        const Candidate original = node->data;
        Candidate scored = original;
        std::string alasan;

        if (applyP(scored, alasan)) {
            ++validP;
        } else {
            allValid = false;
        }
        if (applyR(scored, table, alasan)) {
            ++validR;
        } else {
            allValid = false;
        }

        if (scored.skor_P < 0.0 - 1e-9 || scored.skor_P > 100.0 + 1e-9 ||
            scored.skor_R < 0.0 - 1e-9 || scored.skor_R > 100.0 + 1e-9) {
            allInRange = false;
        }

        const M2ScoreResult ipk = scoreIpk(original.ipk);
        const M2ScoreResult prestasi = scorePrestasi(original.prestasi);
        const M2ScoreResult kontribusi = scoreKontribusi(original.kontribusi);
        const double expectedP = kPWeightIpk * ipk.score +
                                 kPWeightPrestasi * prestasi.score +
                                 kPWeightKontribusi * kontribusi.score;
        if (!nearlyEqual(expectedP, scored.skor_P)) {
            pConsistent = false;
        }

        WilayahScore entry;
        table.find(original.wilayah, entry);
        const M2ScoreResult generasi = scoreGenerasiPertama(original.generasi_pertama);
        const M2ScoreResult belum = scoreBelumPernahBeasiswa(original.belum_pernah_beasiswa);
        const double expectedR = kRWeightWilayah * entry.skor +
                                 kRWeightGenerasi * generasi.score +
                                 kRWeightBelum * belum.score;
        if (!nearlyEqual(expectedR, scored.skor_R)) {
            rConsistent = false;
        }

        node = node->next;
    }

    check(state, allValid && validP == 30 && validR == 30, "dataset: seluruh 30 record P dan R valid");
    check(state, allInRange, "dataset: skor P dan R berada pada 0..100");
    check(state, pConsistent, "dataset: agregasi P konsisten dengan bobot");
    check(state, rConsistent, "dataset: agregasi R konsisten dengan bobot");
}

}  // namespace

int main() {
    TestState state;
    testWilayahQuantileLevels(state);
    testWilayahTable(state);
    testIpk(state);
    testPrestasi(state);
    testKontribusi(state);
    testPCalculation(state);
    testGenerasi(state);
    testBelum(state);
    testRCalculation(state);
    testDatasetIntegration(state);
    std::cout << "\nRingkasan: " << state.passed << " PASS, " << state.failed << " FAIL\n";
    return state.failed == 0 ? 0 : 1;
}

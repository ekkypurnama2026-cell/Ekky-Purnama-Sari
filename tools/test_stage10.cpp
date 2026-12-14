#include "csv_loader.h"
#include "history_stack.h"
#include "linked_list.h"
#include "m1.h"
#include "m2.h"
#include "menu.h"
#include "ranking.h"
#include "scoring.h"
#include "search.h"

#include <cmath>
#include <cstdio>
#include <iostream>
#include <limits>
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

bool categoryAllowed(const std::string& value, const std::vector<std::string>& allowed) {
    for (const std::string& item : allowed) {
        if (value == item) {
            return true;
        }
    }
    return false;
}

bool incomeBandPresent(const LinkedList& list, long long low, long long high, bool upperOpen) {
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const long long value = node->data.pendapatan_per_kapita;
        if (value >= low && (upperOpen ? value <= high : value < high)) {
            return true;
        }
    }
    return false;
}

bool indicatorEqual(const Candidate& a, const Candidate& b) {
    return a.wilayah == b.wilayah &&
           a.pendapatan_per_kapita == b.pendapatan_per_kapita &&
           a.tanggungan == b.tanggungan &&
           a.kondisi_rumah == b.kondisi_rumah &&
           a.aset == b.aset &&
           a.bantuan_sosial == b.bantuan_sosial &&
           std::fabs(a.ipk - b.ipk) < 1e-9 &&
           a.prestasi == b.prestasi &&
           a.kontribusi == b.kontribusi &&
           a.generasi_pertama == b.generasi_pertama &&
           a.belum_pernah_beasiswa == b.belum_pernah_beasiswa &&
           a.data_origin == b.data_origin &&
           a.seed == b.seed;
}

bool nearlyEqual(double a, double b) {
    return std::fabs(a - b) < 1e-9;
}

bool contains(const std::string& text, const std::string& needle) {
    return text.find(needle) != std::string::npos;
}

Candidate makeValidCandidate() {
    Candidate candidate;
    candidate.id = 31;
    candidate.nama = "Calon-31";
    candidate.wilayah = "REGION_06";
    candidate.pendapatan_per_kapita = 500000;
    candidate.tanggungan = 6;
    candidate.kondisi_rumah = "TIDAK_LAYAK_DARURAT";
    candidate.aset = "TIDAK_ADA";
    candidate.bantuan_sosial = "MENERIMA";
    candidate.ipk = 3.90;
    candidate.prestasi = "PROVINSI";
    candidate.kontribusi = "TINGGI";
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

void testDatasetStructure(TestState& state) {
    LinkedList list;
    LoadResult result;
    const bool loaded = loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result);
    check(state, loaded && result.success, "dataset: load berhasil");
    check(state, result.recordsLoaded == 30 && list.count() == 30, "dataset: tepat 30 record");

    const std::vector<std::string> kondisiRumah = {
        "PERMANEN_LAYAK", "SEDERHANA_SEMI_PERMANEN", "TIDAK_LAYAK_DARURAT"};
    const std::vector<std::string> aset = {"MEMADAI", "TERBATAS", "TIDAK_ADA"};
    const std::vector<std::string> bantuan = {"MENERIMA", "TIDAK_MENERIMA"};
    const std::vector<std::string> prestasi = {
        "TIDAK_ADA", "INSTITUSI_PRODI", "UNIVERSITAS_KABUPATEN", "PROVINSI",
        "NASIONAL_INTERNASIONAL"};
    const std::vector<std::string> kontribusi = {"RENDAH", "SEDANG", "TINGGI"};
    const std::vector<std::string> booleanValues = {"YA", "TIDAK"};
    const std::vector<std::string> belumPernahValues = {"BELUM_PERNAH", "PERNAH"};

    std::vector<int> idSeen(31, 0);
    std::vector<int> regionCount(6, 0);
    std::vector<int> tanggunganSeen(8, 0);
    std::vector<int> kondisiSeen(3, 0);
    std::vector<int> asetSeen(3, 0);
    std::vector<int> bantuanSeen(2, 0);
    std::vector<int> prestasiSeen(5, 0);
    std::vector<int> kontribusiSeen(3, 0);
    std::vector<int> generasiSeen(2, 0);
    std::vector<int> belumSeen(2, 0);
    bool idsValid = true;
    bool namesValid = true;
    bool regionsValid = true;
    bool incomeValid = true;
    bool ipkValid = true;
    bool categoriesValid = true;
    bool metadataValid = true;
    bool statusValid = true;
    bool ipkBoundary = false;

    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& c = node->data;
        if (c.id < 1 || c.id > 30 || idSeen[static_cast<std::size_t>(c.id)] != 0) {
            idsValid = false;
        } else {
            idSeen[static_cast<std::size_t>(c.id)] = 1;
        }

        std::string expectedName = "Calon-";
        expectedName += (c.id < 10 ? "0" : "");
        expectedName += std::to_string(c.id);
        if (c.nama != expectedName) {
            namesValid = false;
        }

        if (c.wilayah.size() == 9 && c.wilayah.rfind("REGION_0", 0) == 0) {
            const int regionIndex = c.wilayah[8] - '1';
            if (regionIndex >= 0 && regionIndex < 6) {
                ++regionCount[static_cast<std::size_t>(regionIndex)];
            } else {
                regionsValid = false;
            }
        } else {
            regionsValid = false;
        }

        if (c.pendapatan_per_kapita < 0) {
            incomeValid = false;
        }
        if (!std::isfinite(c.ipk) || c.ipk < 0.0 || c.ipk > 4.0) {
            ipkValid = false;
        }
        if (std::fabs(c.ipk) < 1e-9 || std::fabs(c.ipk - 4.0) < 1e-9) {
            ipkBoundary = true;
        }
        if (c.tanggungan >= 0 && c.tanggungan <= 7) {
            ++tanggunganSeen[static_cast<std::size_t>(c.tanggungan)];
        } else {
            categoriesValid = false;
        }

        if (!categoryAllowed(c.kondisi_rumah, kondisiRumah) ||
            !categoryAllowed(c.aset, aset) || !categoryAllowed(c.bantuan_sosial, bantuan) ||
            !categoryAllowed(c.prestasi, prestasi) || !categoryAllowed(c.kontribusi, kontribusi) ||
            !categoryAllowed(c.generasi_pertama, booleanValues) ||
            !categoryAllowed(c.belum_pernah_beasiswa, belumPernahValues)) {
            categoriesValid = false;
        } else {
            for (std::size_t i = 0; i < kondisiRumah.size(); ++i) {
                if (c.kondisi_rumah == kondisiRumah[i]) {
                    ++kondisiSeen[i];
                }
            }
            for (std::size_t i = 0; i < aset.size(); ++i) {
                if (c.aset == aset[i]) {
                    ++asetSeen[i];
                }
            }
            for (std::size_t i = 0; i < bantuan.size(); ++i) {
                if (c.bantuan_sosial == bantuan[i]) {
                    ++bantuanSeen[i];
                }
            }
            for (std::size_t i = 0; i < prestasi.size(); ++i) {
                if (c.prestasi == prestasi[i]) {
                    ++prestasiSeen[i];
                }
            }
            for (std::size_t i = 0; i < kontribusi.size(); ++i) {
                if (c.kontribusi == kontribusi[i]) {
                    ++kontribusiSeen[i];
                }
            }
            for (std::size_t i = 0; i < booleanValues.size(); ++i) {
                if (c.generasi_pertama == booleanValues[i]) {
                    ++generasiSeen[i];
                }
            }
            for (std::size_t i = 0; i < belumPernahValues.size(); ++i) {
                if (c.belum_pernah_beasiswa == belumPernahValues[i]) {
                    ++belumSeen[i];
                }
            }
        }

        if (c.data_origin != "SYNTHETIC" || c.seed != 42) {
            metadataValid = false;
        }
        if (c.status != Status::VALID) {
            statusValid = false;
        }
    }

    bool allIdsPresent = true;
    for (int id = 1; id <= 30; ++id) {
        if (idSeen[static_cast<std::size_t>(id)] == 0) {
            allIdsPresent = false;
        }
    }

    check(state, idsValid && allIdsPresent, "dataset: ID 1..30 unik dan lengkap");
    check(state, namesValid, "dataset: nama Calon-01..Calon-30");
    check(state, regionsValid, "dataset: wilayah REGION_01..REGION_06 sah");
    check(state, regionCount == std::vector<int>({9, 7, 5, 4, 3, 2}),
          "dataset: frekuensi wilayah 9/7/5/4/3/2");
    check(state, incomeValid, "dataset: pendapatan non-negatif");
    check(state, ipkValid && ipkBoundary, "dataset: IPK 0..4 dengan batas 0.00 dan 4.00");
    check(state, categoriesValid, "dataset: semua kategori dikenal");
    check(state, metadataValid, "dataset: data_origin SYNTHETIC dan seed 42");
    check(state, statusValid, "dataset: semua record dimuat sebagai VALID");

    bool tanggunganRange = true;
    for (int value = 0; value <= 7; ++value) {
        if (tanggunganSeen[static_cast<std::size_t>(value)] == 0) {
            tanggunganRange = false;
        }
    }
    check(state, tanggunganRange, "dataset: tanggungan mencakup 0..7");

    bool kategoriLengkap = true;
    for (int value : kondisiSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : asetSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : bantuanSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : prestasiSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : kontribusiSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : generasiSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : belumSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    check(state, kategoriLengkap, "dataset: seluruh kategori terwakili");
}

void testBoundaryCoverage(TestState& state) {
    LinkedList list;
    LoadResult result;
    loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result);

    const long long expectedBoundary[10] = {
        500000, 500001, 1000000, 1000001, 1500000,
        1500001, 2500000, 2500001, 4000000, 4000001};
    bool boundaryValid = true;
    for (int id = 1; id <= 10; ++id) {
        const Node* node = list.findById(id);
        if (node == nullptr ||
            node->data.pendapatan_per_kapita != expectedBoundary[id - 1]) {
            boundaryValid = false;
        }
    }
    check(state, boundaryValid, "batas: ID 1..10 memakai nilai batas pita pendapatan");

    check(state, incomeBandPresent(list, 0, 500000, true), "pita: <=500.000 terwakili");
    check(state, incomeBandPresent(list, 500001, 1000000, true), "pita: 500.001-1.000.000 terwakili");
    check(state, incomeBandPresent(list, 1000001, 1500000, true), "pita: 1.000.001-1.500.000 terwakili");
    check(state, incomeBandPresent(list, 1500001, 2500000, true), "pita: 1.500.001-2.500.000 terwakili");
    check(state, incomeBandPresent(list, 2500001, 4000000, true), "pita: 2.500.001-4.000.000 terwakili");
    check(state, incomeBandPresent(list, 4000001, std::numeric_limits<long long>::max(), true),
          "pita: >4.000.000 terwakili");
}

void testTieRelation(TestState& state) {
    LinkedList list;
    LoadResult result;
    loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result);

    const Node* eleven = list.findById(11);
    const Node* twelve = list.findById(12);
    check(state, eleven != nullptr && twelve != nullptr, "tie: ID 11 dan 12 ada");
    check(state, eleven != nullptr && twelve != nullptr && indicatorEqual(eleven->data, twelve->data),
          "tie: indikator ID 11 dan 12 identik");
    check(state, eleven != nullptr && twelve != nullptr && eleven->data.id != twelve->data.id,
          "tie: ID 11 dan 12 berbeda identitas");
}

void testScoreFormulaAndRanking(TestState& state) {
    check(state, nearlyEqual(kFinalWeightE + kFinalWeightP + kFinalWeightR, 1.0),
          "formula: bobot akhir berjumlah 100%");
    check(state, nearlyEqual(kM1WeightTotal, 1.0) && nearlyEqual(kPWeightTotal, 1.0) &&
                     nearlyEqual(kRWeightTotal, 1.0),
          "formula: bobot E/P/R masing-masing 100%");
    check(state, nearlyEqual(calculateFinalScore(80.0, 90.0, 70.0), 81.0),
          "formula: S=0.50E+0.30P+0.20R menghasilkan 81.00");
    check(state, nearlyEqual(calculateFinalScore(100.0, 100.0, 100.0), 100.0) &&
                     nearlyEqual(calculateFinalScore(0.0, 0.0, 0.0), 0.0),
          "formula: batas S 0 dan 100");

    LinkedList list;
    check(state, loadDataset(list), "skor: dataset 30 record termuat");
    const ScoreSummary summary = computeScores(list);
    check(state, summary.total == 30 && summary.valid == 30 && summary.incomplete == 0 &&
                     summary.invalid == 0,
          "skor: seluruh record VALID");

    const WilayahTable table = buildWilayahTable(list);
    bool allFinite = true;
    bool allInRange = true;
    bool moduleConsistent = true;
    bool finalConsistent = true;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        if (!std::isfinite(candidate.skor_E) || !std::isfinite(candidate.skor_P) ||
            !std::isfinite(candidate.skor_R) || !std::isfinite(candidate.skor_akhir)) {
            allFinite = false;
        }
        if (candidate.skor_E < -1e-9 || candidate.skor_E > 100.0 + 1e-9 ||
            candidate.skor_P < -1e-9 || candidate.skor_P > 100.0 + 1e-9 ||
            candidate.skor_R < -1e-9 || candidate.skor_R > 100.0 + 1e-9 ||
            candidate.skor_akhir < -1e-9 || candidate.skor_akhir > 100.0 + 1e-9) {
            allInRange = false;
        }
        const M1Result m1 = calculateM1(candidate);
        const PResult p = calculateP(candidate);
        const RResult r = calculateR(candidate, table);
        if (!nearlyEqual(m1.skor_E, candidate.skor_E) ||
            !nearlyEqual(p.skor_P, candidate.skor_P) ||
            !nearlyEqual(r.skor_R, candidate.skor_R)) {
            moduleConsistent = false;
        }
        if (!nearlyEqual(candidate.skor_akhir,
                         calculateFinalScore(candidate.skor_E, candidate.skor_P,
                                             candidate.skor_R))) {
            finalConsistent = false;
        }
    }
    check(state, allFinite, "skor: E/P/R/S semua finite");
    check(state, allInRange, "skor: E/P/R/S berada pada 0..100");
    check(state, moduleConsistent, "skor: agregasi konsisten dengan M1/M2");
    check(state, finalConsistent, "skor: S konsisten dengan E/P/R pada 30 record");

    double firstScore = list.head() == nullptr ? 0.0 : list.head()->data.skor_akhir;
    computeScores(list);
    check(state, list.head() != nullptr && nearlyEqual(firstScore, list.head()->data.skor_akhir),
          "skor: perhitungan ulang idempoten");

    const std::vector<Candidate> ranking = buildRanking(list);
    bool sorted = true;
    for (std::size_t i = 0; i + 1 < ranking.size(); ++i) {
        if (morePriority(ranking[i + 1], ranking[i])) {
            sorted = false;
        }
    }
    check(state, ranking.size() == 30 && sorted, "ranking: 30 record terurut menurun");

    std::ostringstream rankingOut;
    displayRanking(ranking, rankingOut);
    check(state, contains(rankingOut.str(), "Peringkat | ID | Nama") &&
                     contains(rankingOut.str(), " | E | P | R | S") &&
                     contains(rankingOut.str(), "90.00"),
          "ranking: menampilkan urutan, komponen, dan dua desimal");

    int pos11 = -1;
    int pos12 = -1;
    for (std::size_t i = 0; i < ranking.size(); ++i) {
        if (ranking[i].id == 11) {
            pos11 = static_cast<int>(i);
        }
        if (ranking[i].id == 12) {
            pos12 = static_cast<int>(i);
        }
    }
    check(state, pos11 >= 0 && pos12 == pos11 + 1, "ranking: tie ID 11/12 diurutkan oleh ID");

    check(state, linearSearchById(list, 1).size() == 1 && linearSearchById(list, 999).empty(),
          "searching: ID ditemukan dan tidak ditemukan");
    check(state, linearSearchByWilayah(list, "REGION_01").size() == 9 &&
                     linearSearchByWilayah(list, "REGION_99").empty(),
          "searching: wilayah ditemukan dan tidak ditemukan");
}

void testRubricBoundaries(TestState& state) {
    const long long income[] = {500000, 500001, 1000000, 1000001, 1500000,
                                1500001, 2500000, 2500001, 4000000, 4000001};
    const double expected[] = {100.0, 80.0, 80.0, 60.0, 60.0, 40.0, 40.0, 20.0, 20.0, 0.0};
    bool incomeBoundary = true;
    for (std::size_t i = 0; i < 10; ++i) {
        if (!nearlyEqual(scorePendapatan(income[i]).score, expected[i])) {
            incomeBoundary = false;
        }
    }
    check(state, incomeBoundary, "rubrik: seluruh batas pita pendapatan sesuai");

    check(state, nearlyEqual(scoreIpk(0.0).score, 0.0) &&
                     nearlyEqual(scoreIpk(2.0).score, 50.0) &&
                     nearlyEqual(scoreIpk(4.0).score, 100.0),
          "rubrik: IPK 0/2/4 menghasilkan 0/50/100");
    check(state, nearlyEqual(scorePrestasi("TIDAK_ADA").score, 0.0) &&
                     nearlyEqual(scorePrestasi("NASIONAL_INTERNASIONAL").score, 100.0),
          "rubrik: batas prestasi sesuai");
    check(state, nearlyEqual(scoreBantuanSosial("MENERIMA").score, 100.0) &&
                     nearlyEqual(scoreBantuanSosial("TIDAK_MENERIMA").score, 0.0),
          "rubrik: bantuan sosial sesuai");

    LinkedList list;
    check(state, loadDataset(list), "rubrik: dataset 30 record termuat");
    const WilayahTable table = buildWilayahTable(list);
    bool wilayahBoundary = true;
    WilayahScore score;
    if (!table.find("REGION_01", score) || !nearlyEqual(score.skor, 0.0)) {
        wilayahBoundary = false;
    }
    if (!table.find("REGION_03", score) || !nearlyEqual(score.skor, 50.0)) {
        wilayahBoundary = false;
    }
    if (!table.find("REGION_06", score) || !nearlyEqual(score.skor, 100.0)) {
        wilayahBoundary = false;
    }
    check(state, wilayahBoundary, "rubrik: kuantil wilayah 0/50/100 sesuai");
}

void testStatusExclusion(TestState& state) {
    Candidate candidate = makeValidCandidate();
    std::string reason;
    check(state, classifyCandidate(candidate, reason) == Status::VALID && reason.empty(),
          "status: candidate sah VALID");

    candidate = makeValidCandidate();
    candidate.bantuan_sosial = "TIDAK_DIKETAHUI";
    check(state, classifyCandidate(candidate, reason) == Status::DATA_INCOMPLETE &&
                     contains(reason, "Bantuan sosial"),
          "status: bantuan tidak diketahui DATA_INCOMPLETE");

    candidate = makeValidCandidate();
    candidate.generasi_pertama = "TIDAK_DIKETAHUI";
    check(state, classifyCandidate(candidate, reason) == Status::DATA_INCOMPLETE,
          "status: generasi tidak diketahui DATA_INCOMPLETE");

    candidate = makeValidCandidate();
    candidate.belum_pernah_beasiswa = "TIDAK_DIKETAHUI";
    check(state, classifyCandidate(candidate, reason) == Status::DATA_INCOMPLETE,
          "status: riwayat beasiswa tidak diketahui DATA_INCOMPLETE");

    candidate = makeValidCandidate();
    candidate.pendapatan_per_kapita = -1;
    check(state, classifyCandidate(candidate, reason) == Status::INVALID &&
                     contains(reason, "Pendapatan"),
          "status: pendapatan negatif INVALID");

    candidate = makeValidCandidate();
    candidate.ipk = 4.1;
    check(state, classifyCandidate(candidate, reason) == Status::INVALID,
          "status: IPK di luar 0..4 INVALID");

    candidate = makeValidCandidate();
    candidate.prestasi = "LAINNYA";
    check(state, classifyCandidate(candidate, reason) == Status::INVALID,
          "status: kategori tak dikenal INVALID");

    candidate = makeValidCandidate();
    candidate.nama.clear();
    candidate.pendapatan_per_kapita = -5;
    check(state, classifyCandidate(candidate, reason) == Status::INVALID,
          "status: INVALID mengalahkan DATA_INCOMPLETE");

    LinkedList list;
    check(state, loadDataset(list), "status: dataset 30 record termuat");
    Candidate incomplete = makeValidCandidate();
    incomplete.id = 32;
    incomplete.nama = "Incomplete-32";
    incomplete.bantuan_sosial = "TIDAK_DIKETAHUI";
    resetScores(incomplete);
    check(state, list.insert(incomplete), "status: sisip record incomplete");
    Candidate invalid = makeValidCandidate();
    invalid.id = 33;
    invalid.nama = "Invalid-33";
    invalid.pendapatan_per_kapita = -1;
    resetScores(invalid);
    check(state, list.insert(invalid), "status: sisip record invalid");

    const ScoreSummary summary = computeScores(list);
    check(state, summary.total == 32 && summary.valid == 30 && summary.incomplete == 1 &&
                     summary.invalid == 1,
          "status: ringkasan 30 VALID, 1 incomplete, 1 invalid");
    const Node* incompleteNode = list.findById(32);
    const Node* invalidNode = list.findById(33);
    check(state, incompleteNode != nullptr &&
                     incompleteNode->data.status == Status::DATA_INCOMPLETE &&
                     std::isnan(incompleteNode->data.skor_akhir) &&
                     !incompleteNode->data.alasan_status.empty(),
          "status: incomplete bertanda NaN dan memiliki alasan");
    check(state, invalidNode != nullptr && invalidNode->data.status == Status::INVALID &&
                     std::isnan(invalidNode->data.skor_akhir) &&
                     !invalidNode->data.alasan_status.empty(),
          "status: invalid bertanda NaN dan memiliki alasan");

    const std::vector<Candidate> ranking = buildRanking(list);
    check(state, ranking.size() == 30 && !hasId(ranking, 32) && !hasId(ranking, 33),
          "status: non-VALID tidak masuk ranking");
    std::ostringstream excluded;
    displayExcluded(list, excluded);
    check(state, contains(excluded.str(), "DATA_INCOMPLETE") &&
                     contains(excluded.str(), "INVALID") &&
                     contains(excluded.str(), "Bantuan sosial tidak diketahui") &&
                     contains(excluded.str(), "Pendapatan negatif"),
          "status: alasan pengecualian ditampilkan");
}

void testMenuIntegration(TestState& state) {
    const std::string path = "/tmp/opencode/stage10_menu.csv";
    std::remove(path.c_str());

    const std::string input =
        "2\n"
        "31\nCalon-31\nREGION_06\n500000\n6\nTIDAK_LAYAK_DARURAT\nTIDAK_ADA\n"
        "MENERIMA\n3.90\nPROVINSI\nTINGGI\nYA\nBELUM_PERNAH\n"
        "5\n"
        "6\n"
        "7\n1\n31\n"
        "3\n31\nCalon-31-Edit\nREGION_05\n600000\n4\nSEDERHANA_SEMI_PERMANEN\n"
        "TERBATAS\nTIDAK_MENERIMA\n3.70\nUNIVERSITAS_KABUPATEN\nSEDANG\nTIDAK\nPERNAH\n"
        "4\n31\ny\n"
        "8\ny\n"
        "9\n" + path + "\n"
        "10\n" + path + "\n"
        "abc\n\n99\n"
        "11\n";
    const std::string output = runMenu(input, "data/dataset_synthetic.csv");

    check(state, contains(output, "Dataset awal dimuat: 30 record, VALID=30"),
          "menu: dataset awal dimuat");
    check(state, contains(output, "Hitung skor selesai") && contains(output, "VALID=31"),
          "menu: hitung skor mencakup record baru");
    check(state, contains(output, "Peringkat | ID | Nama"),
          "menu: ranking ditampilkan");
    check(state, contains(output, "ID 31 | Calon-31"),
          "menu: pencarian ID menemukan record baru");
    check(state, contains(output, "Record diubah.") && contains(output, "UBAH - ID 31"),
          "menu: ubah record berhasil");
    check(state, contains(output, "Record dihapus.") && contains(output, "Penghapusan dibatalkan."),
          "menu: hapus dan undo berhasil");
    check(state, contains(output, "Riwayat (lama -> baru)"),
          "menu: riwayat ditampilkan");
    check(state, contains(output, "CSV berhasil disimpan") &&
                     contains(output, "CSV berhasil dimuat: 31 record"),
          "menu: simpan dan muat CSV berhasil");
    check(state, contains(output, "Input harus berupa angka.") &&
                     contains(output, "Input tidak boleh kosong.") &&
                     contains(output, "Pilihan di luar menu."),
          "menu: input salah ditolak tanpa crash");
    check(state, contains(output, "Keluar."), "menu: keluar bersih");

    LinkedList saved;
    LoadResult savedResult;
    check(state, loadCandidatesFromCsv(path, saved, savedResult) &&
                     savedResult.recordsLoaded == 31,
          "menu: CSV hasil menu dapat dimuat ulang");
    const Node* savedNode = saved.findById(31);
    check(state, savedNode != nullptr && savedNode->data.nama == "Calon-31-Edit",
          "menu: perubahan tersimpan di CSV");
    std::remove(path.c_str());

    const std::string eofOutput = runMenu("", "data/dataset_synthetic.csv");
    check(state, contains(eofOutput, "EOF terdeteksi"),
          "menu: EOF keluar tanpa infinite loop");

    const std::string missingPath = "/tmp/opencode/stage10_missing.csv";
    std::remove(missingPath.c_str());
    const std::string emptyOutput =
        runMenu("1\n5\n6\n7\n11\n", missingPath);
    check(state, contains(emptyOutput, "Aplikasi berjalan dengan list kosong.") &&
                     contains(emptyOutput, "List kosong.") &&
                     contains(emptyOutput, "Ranking kosong") &&
                     contains(emptyOutput, "Hitung skor selesai: total=0"),
          "menu: list kosong ditangani");
}

}  // namespace

int main() {
    TestState state;
    testDatasetStructure(state);
    testBoundaryCoverage(state);
    testTieRelation(state);
    testScoreFormulaAndRanking(state);
    testRubricBoundaries(state);
    testStatusExclusion(state);
    testMenuIntegration(state);
    std::cout << "\nRingkasan: " << state.passed << " PASS, " << state.failed << " FAIL\n";
    return state.failed == 0 ? 0 : 1;
}

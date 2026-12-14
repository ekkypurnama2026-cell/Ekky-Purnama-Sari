#include "csv_loader.h"
#include "linked_list.h"
#include "m1.h"
#include "m2.h"
#include "ranking.h"
#include "scoring.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

constexpr const char* kDatasetPath = "data/dataset_synthetic.csv";
constexpr double kEpsilon = 1e-9;

struct CheckState {
    int passed = 0;
    int failed = 0;
};

struct NumericStats {
    double min = 0.0;
    double max = 0.0;
    double mean = 0.0;
    double median = 0.0;
    double q1 = 0.0;
    double q3 = 0.0;
    int lowerOutliers = 0;
    int upperOutliers = 0;
};

struct Frequency {
    std::string label;
    int count = 0;
};

struct Scenario {
    std::string name;
    double e = 0.0;
    double p = 0.0;
    double r = 0.0;
};

void check(CheckState& state, bool condition, const std::string& name) {
    if (condition) {
        ++state.passed;
        std::cout << "[PASS] " << name << '\n';
    } else {
        ++state.failed;
        std::cout << "[FAIL] " << name << '\n';
    }
}

bool nearlyEqual(double left, double right) {
    return std::fabs(left - right) <= kEpsilon;
}

bool inRange(double value, double low, double high) {
    return std::isfinite(value) && value >= low - kEpsilon && value <= high + kEpsilon;
}

std::vector<double> collectValues(const LinkedList& list, double Candidate::*field) {
    std::vector<double> values;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        values.push_back(node->data.*field);
    }
    return values;
}

std::vector<double> collectRawValues(const LinkedList& list, int mode) {
    std::vector<double> values;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        if (mode == 0) {
            values.push_back(static_cast<double>(candidate.pendapatan_per_kapita));
        } else if (mode == 1) {
            values.push_back(static_cast<double>(candidate.tanggungan));
        } else {
            values.push_back(candidate.ipk);
        }
    }
    return values;
}

double percentileSorted(const std::vector<double>& sorted, double fraction) {
    if (sorted.empty()) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    if (sorted.size() == 1) {
        return sorted[0];
    }
    const double position = fraction * static_cast<double>(sorted.size() - 1);
    const std::size_t lower = static_cast<std::size_t>(position);
    const std::size_t upper = lower + 1 < sorted.size() ? lower + 1 : lower;
    const double weight = position - static_cast<double>(lower);
    return sorted[lower] * (1.0 - weight) + sorted[upper] * weight;
}

NumericStats descriptive(std::vector<double> values) {
    NumericStats stats;
    if (values.empty()) {
        stats.min = std::numeric_limits<double>::quiet_NaN();
        stats.max = stats.min;
        stats.mean = stats.min;
        stats.median = stats.min;
        stats.q1 = stats.min;
        stats.q3 = stats.min;
        return stats;
    }
    std::sort(values.begin(), values.end());
    double sum = 0.0;
    for (double value : values) {
        sum += value;
    }
    stats.min = values.front();
    stats.max = values.back();
    stats.mean = sum / static_cast<double>(values.size());
    stats.median = percentileSorted(values, 0.5);
    stats.q1 = percentileSorted(values, 0.25);
    stats.q3 = percentileSorted(values, 0.75);
    const double iqr = stats.q3 - stats.q1;
    const double lowFence = stats.q1 - 1.5 * iqr;
    const double highFence = stats.q3 + 1.5 * iqr;
    for (double value : values) {
        if (value < lowFence) {
            ++stats.lowerOutliers;
        }
        if (value > highFence) {
            ++stats.upperOutliers;
        }
    }
    return stats;
}

void printStats(const std::string& name, const NumericStats& stats) {
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "STAT " << name << " min=" << stats.min << " max=" << stats.max
              << " mean=" << stats.mean << " median=" << stats.median
              << " q1=" << stats.q1 << " q3=" << stats.q3
              << " outlier_low=" << stats.lowerOutliers
              << " outlier_high=" << stats.upperOutliers << '\n';
    std::cout.unsetf(std::ios::floatfield);
}

std::vector<Frequency> collectFrequencies(const LinkedList& list, int field) {
    std::vector<Frequency> result;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        std::string label;
        if (field == 0) {
            label = candidate.wilayah;
        } else if (field == 1) {
            if (candidate.pendapatan_per_kapita <= 500000) {
                label = "BAND_1";
            } else if (candidate.pendapatan_per_kapita <= 1000000) {
                label = "BAND_2";
            } else if (candidate.pendapatan_per_kapita <= 1500000) {
                label = "BAND_3";
            } else if (candidate.pendapatan_per_kapita <= 2500000) {
                label = "BAND_4";
            } else if (candidate.pendapatan_per_kapita <= 4000000) {
                label = "BAND_5";
            } else {
                label = "BAND_6";
            }
        } else if (field == 2) {
            label = candidate.kondisi_rumah;
        } else if (field == 3) {
            label = candidate.aset;
        } else if (field == 4) {
            label = candidate.bantuan_sosial;
        } else if (field == 5) {
            label = candidate.prestasi;
        } else if (field == 6) {
            label = candidate.kontribusi;
        } else if (field == 7) {
            label = candidate.generasi_pertama;
        } else {
            label = candidate.belum_pernah_beasiswa;
        }
        bool found = false;
        for (Frequency& entry : result) {
            if (entry.label == label) {
                ++entry.count;
                found = true;
                break;
            }
        }
        if (!found) {
            result.push_back(Frequency{label, 1});
        }
    }
    return result;
}

void printFrequencies(const std::string& name, const std::vector<Frequency>& frequencies) {
    for (const Frequency& entry : frequencies) {
        std::cout << "FREQ " << name << " " << entry.label << "=" << entry.count << '\n';
    }
}

bool allFiniteScores(const LinkedList& list) {
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        const double scores[] = {candidate.skor_pendapatan, candidate.skor_tanggungan,
                                 candidate.skor_rumah,     candidate.skor_aset,
                                 candidate.skor_bantuan,    candidate.skor_ipk,
                                 candidate.skor_prestasi,   candidate.skor_kontribusi,
                                 candidate.skor_wilayah,    candidate.skor_generasi,
                                 candidate.skor_belum_pernah, candidate.skor_E,
                                 candidate.skor_P,          candidate.skor_R,
                                 candidate.skor_akhir};
        for (double score : scores) {
            if (!std::isfinite(score)) {
                return false;
            }
        }
    }
    return true;
}

bool allScoresInRange(const LinkedList& list) {
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        if (!inRange(candidate.skor_E, 0.0, 100.0) ||
            !inRange(candidate.skor_P, 0.0, 100.0) ||
            !inRange(candidate.skor_R, 0.0, 100.0) ||
            !inRange(candidate.skor_akhir, 0.0, 100.0)) {
            return false;
        }
    }
    return true;
}

bool finalFormulaConsistent(const LinkedList& list) {
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        const double expected = kFinalWeightE * candidate.skor_E +
                                kFinalWeightP * candidate.skor_P +
                                kFinalWeightR * candidate.skor_R;
        if (!nearlyEqual(expected, candidate.skor_akhir)) {
            return false;
        }
    }
    return true;
}

bool moduleFormulaConsistent(const LinkedList& list) {
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        const double expectedE = kM1WeightPendapatan * candidate.skor_pendapatan +
                                 kM1WeightTanggungan * candidate.skor_tanggungan +
                                 kM1WeightRumah * candidate.skor_rumah +
                                 kM1WeightAset * candidate.skor_aset +
                                 kM1WeightBantuan * candidate.skor_bantuan;
        const double expectedP = kPWeightIpk * candidate.skor_ipk +
                                 kPWeightPrestasi * candidate.skor_prestasi +
                                 kPWeightKontribusi * candidate.skor_kontribusi;
        const double expectedR = kRWeightWilayah * candidate.skor_wilayah +
                                 kRWeightGenerasi * candidate.skor_generasi +
                                 kRWeightBelum * candidate.skor_belum_pernah;
        if (!nearlyEqual(expectedE, candidate.skor_E) ||
            !nearlyEqual(expectedP, candidate.skor_P) ||
            !nearlyEqual(expectedR, candidate.skor_R)) {
            return false;
        }
    }
    return true;
}

bool derivedScoresMatchRecomputation(const LinkedList& list) {
    const WilayahTable table = buildWilayahTable(list);
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        const M1Result m1 = calculateM1(candidate);
        const PResult p = calculateP(candidate);
        const RResult r = calculateR(candidate, table);
        if (m1.status != Status::VALID || p.status != Status::VALID ||
            r.status != Status::VALID) {
            return false;
        }
        if (!nearlyEqual(m1.skor_E, candidate.skor_E) ||
            !nearlyEqual(p.skor_P, candidate.skor_P) ||
            !nearlyEqual(r.skor_R, candidate.skor_R) ||
            !nearlyEqual(r.skor_wilayah, candidate.skor_wilayah)) {
            return false;
        }
    }
    return true;
}

bool indicatorRubricsConsistent(const LinkedList& list) {
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        if (!nearlyEqual(scorePendapatan(candidate.pendapatan_per_kapita).score,
                         candidate.skor_pendapatan) ||
            !nearlyEqual(scoreTanggungan(candidate.tanggungan).score,
                         candidate.skor_tanggungan) ||
            !nearlyEqual(scoreBantuanSosial(candidate.bantuan_sosial).score,
                         candidate.skor_bantuan) ||
            !nearlyEqual(scoreIpk(candidate.ipk).score, candidate.skor_ipk) ||
            !nearlyEqual(scorePrestasi(candidate.prestasi).score, candidate.skor_prestasi)) {
            return false;
        }
    }
    return true;
}

bool incomeBoundaryScoresPresent(const LinkedList& list) {
    bool at500000 = false;
    bool at500001 = false;
    bool at4000000 = false;
    bool above4000000 = false;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const long long income = node->data.pendapatan_per_kapita;
        const double score = node->data.skor_pendapatan;
        if (income == 500000 && nearlyEqual(score, 100.0)) {
            at500000 = true;
        }
        if (income == 500001 && nearlyEqual(score, 80.0)) {
            at500001 = true;
        }
        if (income == 4000000 && nearlyEqual(score, 20.0)) {
            at4000000 = true;
        }
        if (income == 4000001 && nearlyEqual(score, 0.0)) {
            above4000000 = true;
        }
    }
    return at500000 && at500001 && at4000000 && above4000000;
}

bool maxEqualsMinFallback() {
    return nearlyEqual(normalizeBenefit(7.0, 7.0, 7.0), 50.0) &&
           nearlyEqual(normalizeCost(7.0, 7.0, 7.0), 50.0) &&
           nearlyEqual(normalizeUrgency(7.0, 7.0, 7.0), 50.0);
}

bool zeroDivisionGuarded() {
    return std::isnan(normalizeBenefit(1.0, 2.0, 1.0)) &&
           std::isnan(normalizeCost(1.0, 2.0, 1.0)) &&
           std::isnan(normalizeUrgency(1.0, 2.0, 1.0));
}

const Candidate* findById(const LinkedList& list, int id) {
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        if (node->data.id == id) {
            return &node->data;
        }
    }
    return nullptr;
}

bool tiePairConsistent(const LinkedList& list) {
    const Candidate* left = findById(list, 11);
    const Candidate* right = findById(list, 12);
    if (left == nullptr || right == nullptr) {
        return false;
    }
    const bool rawEqual = left->pendapatan_per_kapita == right->pendapatan_per_kapita &&
                          left->tanggungan == right->tanggungan &&
                          left->kondisi_rumah == right->kondisi_rumah &&
                          left->aset == right->aset &&
                          left->bantuan_sosial == right->bantuan_sosial &&
                          nearlyEqual(left->ipk, right->ipk) &&
                          left->prestasi == right->prestasi &&
                          left->kontribusi == right->kontribusi &&
                          left->wilayah == right->wilayah;
    const bool scoreEqual = nearlyEqual(left->skor_E, right->skor_E) &&
                            nearlyEqual(left->skor_P, right->skor_P) &&
                            nearlyEqual(left->skor_R, right->skor_R) &&
                            nearlyEqual(left->skor_akhir, right->skor_akhir);
    return rawEqual && scoreEqual;
}

bool checkCategoryFrequencies(const LinkedList& list) {
    const std::vector<Frequency> frequencies = collectFrequencies(list, 0);
    int total = 0;
    for (const Frequency& entry : frequencies) {
        total += entry.count;
    }
    return total == 30 && frequencies.size() == 6;
}

std::vector<std::pair<int, double>> scenarioRanking(const LinkedList& list,
                                                    const Scenario& scenario) {
    std::vector<std::pair<int, double>> ranking;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        const double score = scenario.e * candidate.skor_E +
                             scenario.p * candidate.skor_P +
                             scenario.r * candidate.skor_R;
        ranking.push_back(std::make_pair(candidate.id, score));
    }
    for (std::size_t i = 0; i + 1 < ranking.size(); ++i) {
        std::size_t selected = i;
        for (std::size_t j = i + 1; j < ranking.size(); ++j) {
            const bool leftWins = ranking[j].second > ranking[selected].second + kEpsilon;
            const bool tieById = std::fabs(ranking[j].second - ranking[selected].second) <=
                                     kEpsilon &&
                                 ranking[j].first < ranking[selected].first;
            if (leftWins || tieById) {
                selected = j;
            }
        }
        if (selected != i) {
            std::swap(ranking[i], ranking[selected]);
        }
    }
    return ranking;
}

void printScenario(const std::string& name, const std::vector<std::pair<int, double>>& ranking) {
    std::cout << "SCENARIO " << name << " top3=" << ranking[0].first << ","
              << ranking[1].first << "," << ranking[2].first << '\n';
}

bool categoriesMatchDataDictionary(const LinkedList& list) {
    const std::vector<Frequency> regions = collectFrequencies(list, 0);
    const std::vector<Frequency> rumah = collectFrequencies(list, 2);
    const std::vector<Frequency> aset = collectFrequencies(list, 3);
    const std::vector<Frequency> bantuan = collectFrequencies(list, 4);
    const std::vector<Frequency> prestasi = collectFrequencies(list, 5);
    const std::vector<Frequency> kontribusi = collectFrequencies(list, 6);
    const std::vector<Frequency> generasi = collectFrequencies(list, 7);
    const std::vector<Frequency> belum = collectFrequencies(list, 8);
    return regions.size() == 6 && rumah.size() == 3 && aset.size() == 3 &&
           bantuan.size() == 2 && prestasi.size() == 5 && kontribusi.size() == 3 &&
           generasi.size() == 2 && belum.size() == 2;
}

bool valueFrequenciesMatchDataDictionary(const LinkedList& list) {
    int incomeBands[6] = {0, 0, 0, 0, 0, 0};
    int tanggunganCounts[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    double ipkMin = std::numeric_limits<double>::infinity();
    double ipkMax = -std::numeric_limits<double>::infinity();
    bool hasIpkZero = false;
    bool hasIpkFour = false;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        const long long income = candidate.pendapatan_per_kapita;
        int band = 5;
        if (income <= 500000) {
            band = 0;
        } else if (income <= 1000000) {
            band = 1;
        } else if (income <= 1500000) {
            band = 2;
        } else if (income <= 2500000) {
            band = 3;
        } else if (income <= 4000000) {
            band = 4;
        }
        ++incomeBands[band];
        if (candidate.tanggungan >= 0 && candidate.tanggungan <= 7) {
            ++tanggunganCounts[candidate.tanggungan];
        }
        ipkMin = std::min(ipkMin, candidate.ipk);
        ipkMax = std::max(ipkMax, candidate.ipk);
        if (nearlyEqual(candidate.ipk, 0.0)) {
            hasIpkZero = true;
        }
        if (nearlyEqual(candidate.ipk, 4.0)) {
            hasIpkFour = true;
        }
    }
    const int expectedIncome[6] = {3, 8, 8, 7, 3, 1};
    const int expectedTanggungan[8] = {4, 5, 4, 3, 8, 1, 4, 1};
    for (int i = 0; i < 6; ++i) {
        if (incomeBands[i] != expectedIncome[i]) {
            return false;
        }
    }
    for (int i = 0; i < 8; ++i) {
        if (tanggunganCounts[i] != expectedTanggungan[i]) {
            return false;
        }
    }
    return nearlyEqual(ipkMin, 0.0) && nearlyEqual(ipkMax, 4.0) && hasIpkZero && hasIpkFour;
}

}  // namespace

int main() {
    CheckState state;

    LinkedList list;
    LoadResult loadResult;
    const bool loaded = loadCandidatesFromCsv(kDatasetPath, list, loadResult);
    check(state, loaded, "V11-01 CSV loader menerima dataset");
    check(state, loaded && loadResult.recordsLoaded == 30, "V11-02 tepat 30 record");
    check(state, loaded && list.count() == 30, "V11-03 jumlah node linked list 30");

    ScoreSummary summary = computeScores(list);
    check(state, summary.total == 30 && summary.valid == 30 && summary.incomplete == 0 &&
                     summary.invalid == 0,
          "V11-04 status 30 VALID, 0 DATA_INCOMPLETE, 0 INVALID");

    bool uniqueIds = true;
    bool metadataValid = true;
    bool numericRangesValid = true;
    bool categoriesValid = true;
    std::vector<int> ids;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        for (int id : ids) {
            if (id == candidate.id) {
                uniqueIds = false;
            }
        }
        ids.push_back(candidate.id);
        if (candidate.data_origin != "SYNTHETIC" || candidate.seed != 42 ||
            candidate.nama.empty() || candidate.wilayah.empty()) {
            metadataValid = false;
        }
        if (candidate.pendapatan_per_kapita < 0 || candidate.tanggungan < 0 ||
            !inRange(candidate.ipk, 0.0, 4.0)) {
            numericRangesValid = false;
        }
        std::string classifyReason;
        const Status classified = classifyCandidate(candidate, classifyReason);
        const std::string bantuanAllowed[] = {"MENERIMA", "TIDAK_MENERIMA"};
        bool bantuanValid = false;
        for (const std::string& allowed : bantuanAllowed) {
            if (candidate.bantuan_sosial == allowed) {
                bantuanValid = true;
            }
        }
        const std::string generasiAllowed[] = {"YA", "TIDAK"};
        bool generasiValid = false;
        for (const std::string& allowed : generasiAllowed) {
            if (candidate.generasi_pertama == allowed) {
                generasiValid = true;
            }
        }
        const std::string belumAllowed[] = {"BELUM_PERNAH", "PERNAH"};
        bool belumValid = false;
        for (const std::string& allowed : belumAllowed) {
            if (candidate.belum_pernah_beasiswa == allowed) {
                belumValid = true;
            }
        }
        if (classified != Status::VALID || !bantuanValid || !generasiValid || !belumValid) {
            categoriesValid = false;
        }
    }
    check(state, uniqueIds, "V11-05 ID unik");
    check(state, metadataValid, "V11-06 metadata SYNTHETIC, seed 42, field wajib hadir");
    check(state, numericRangesValid, "V11-07 tipe dan rentang numerik sah");
    check(state, categoriesValid, "V11-08 kategori sah dan tidak ada angka default diam-diam");
    check(state, categoriesMatchDataDictionary(list),
          "V11-09 distribusi kategori sesuai data dictionary");
    check(state, valueFrequenciesMatchDataDictionary(list),
          "V11-10 frekuensi pita pendapatan, tanggungan, dan batas IPK sesuai data dictionary");

    check(state, allFiniteScores(list), "V11-11 seluruh skor finite (tidak NaN/INF)");
    check(state, allScoresInRange(list), "V11-12 skor modul dan akhir berada pada 0..100");
    check(state, moduleFormulaConsistent(list), "V11-13 agregasi E/P/R sesuai bobot modul");
    check(state, finalFormulaConsistent(list), "V11-14 formula akhir 0.50E+0.30P+0.20R konsisten");
    check(state, derivedScoresMatchRecomputation(list),
          "V11-15 skor turunan cocok dengan perhitungan ulang");
    check(state, indicatorRubricsConsistent(list),
          "V11-16 rubrik indikator eksplisit konsisten");
    check(state, incomeBoundaryScoresPresent(list),
          "V11-17 batas pita pendapatan 500000/500001/4000000/4000001 benar");
    check(state, maxEqualsMinFallback(), "V11-18 max==min => 50; min>max => NaN");
    check(state, zeroDivisionGuarded(), "V11-19 pembagian nol dinormalisasi ke NaN, bukan 0");
    check(state, tiePairConsistent(list), "V11-20 pasangan tie ID 11/12 identik dan skor sama");
    check(state, checkCategoryFrequencies(list), "V11-21 enam wilayah dengan total 30 record");

    const std::vector<Candidate> ranking = buildRanking(list);
    check(state, ranking.size() == 30, "V11-22 ranking hanya memuat 30 record VALID");
    bool rankingSorted = true;
    for (std::size_t i = 0; i + 1 < ranking.size(); ++i) {
        if (morePriority(ranking[i + 1], ranking[i])) {
            rankingSorted = false;
        }
    }
    check(state, rankingSorted, "V11-23 urutan ranking deterministik sesuai tie-break");

    const NumericStats incomeStats = descriptive(collectRawValues(list, 0));
    const NumericStats tanggunganStats = descriptive(collectRawValues(list, 1));
    const NumericStats ipkStats = descriptive(collectRawValues(list, 2));
    const NumericStats eStats = descriptive(collectValues(list, &Candidate::skor_E));
    const NumericStats pStats = descriptive(collectValues(list, &Candidate::skor_P));
    const NumericStats rStats = descriptive(collectValues(list, &Candidate::skor_R));
    const NumericStats sStats = descriptive(collectValues(list, &Candidate::skor_akhir));

    printStats("pendapatan", incomeStats);
    printStats("tanggungan", tanggunganStats);
    printStats("ipk", ipkStats);
    printStats("E", eStats);
    printStats("P", pStats);
    printStats("R", rStats);
    printStats("S", sStats);
    printFrequencies("wilayah", collectFrequencies(list, 0));
    printFrequencies("pendapatan_band", collectFrequencies(list, 1));
    printFrequencies("kondisi_rumah", collectFrequencies(list, 2));
    printFrequencies("aset", collectFrequencies(list, 3));
    printFrequencies("bantuan_sosial", collectFrequencies(list, 4));
    printFrequencies("prestasi", collectFrequencies(list, 5));
    printFrequencies("kontribusi", collectFrequencies(list, 6));
    printFrequencies("generasi_pertama", collectFrequencies(list, 7));
    printFrequencies("belum_pernah_beasiswa", collectFrequencies(list, 8));
    printStats("skor_wilayah", descriptive(collectValues(list, &Candidate::skor_wilayah)));

    const std::vector<Scenario> scenarios = {
        {"BASELINE", kFinalWeightE, kFinalWeightP, kFinalWeightR},
        {"WHATIF_E60P25R15", 0.60, 0.25, 0.15},
        {"WHATIF_E40P35R25", 0.40, 0.35, 0.25},
        {"WHATIF_E40P20R40", 0.40, 0.20, 0.40},
        {"WHATIF_EQUAL", 1.0 / 3.0, 1.0 / 3.0, 1.0 / 3.0}};

    for (const Scenario& scenario : scenarios) {
        check(state, nearlyEqual(scenario.e + scenario.p + scenario.r, 1.0),
              "V11-24 bobot skenario " + scenario.name + " berjumlah 100%");
        printScenario(scenario.name, scenarioRanking(list, scenario));
    }
    check(state, nearlyEqual(kFinalWeightE + kFinalWeightP + kFinalWeightR, 1.0),
          "V11-25 bobot baseline tidak diubah dan berjumlah 100%");

    std::cout << "SUMMARY checks=" << (state.passed + state.failed)
              << " pass=" << state.passed << " fail=" << state.failed << '\n';
    return state.failed == 0 ? 0 : 1;
}

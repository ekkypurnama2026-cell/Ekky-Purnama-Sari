#include "csv_loader.h"
#include "linked_list.h"
#include "m1.h"

#include <cmath>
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

void testGenericConversion(TestState& state) {
    check(state, nearlyEqual(normalizeBenefit(0.0, 0.0, 10.0), 0.0), "benefit: minimum = 0");
    check(state, nearlyEqual(normalizeBenefit(5.0, 0.0, 10.0), 50.0), "benefit: tengah = 50");
    check(state, nearlyEqual(normalizeBenefit(10.0, 0.0, 10.0), 100.0), "benefit: maksimum = 100");

    check(state, nearlyEqual(normalizeCost(0.0, 0.0, 10.0), 100.0), "cost: minimum = 100");
    check(state, nearlyEqual(normalizeCost(5.0, 0.0, 10.0), 50.0), "cost: tengah = 50");
    check(state, nearlyEqual(normalizeCost(10.0, 0.0, 10.0), 0.0), "cost: maksimum = 0");

    check(state, nearlyEqual(normalizeUrgency(7.5, 5.0, 10.0), 50.0), "urgency: skala seperti benefit");

    check(state, nearlyEqual(normalizeBenefit(2.0, 2.0, 2.0), 50.0), "max==min benefit = 50");
    check(state, nearlyEqual(normalizeCost(2.0, 2.0, 2.0), 50.0), "max==min cost = 50");
    check(state, nearlyEqual(normalizeUrgency(2.0, 2.0, 2.0), 50.0), "max==min urgency = 50");

    check(state, std::isnan(normalizeBenefit(std::nan(""), 0.0, 10.0)), "benefit: input NaN = NaN");
    check(state, std::isnan(normalizeBenefit(5.0, 10.0, 0.0)), "benefit: max<min = NaN");
    check(state, std::isnan(normalizeCost(5.0, 10.0, 0.0)), "cost: max<min = NaN");

    check(state, nearlyEqual(ordinalUrgency(0), 0.0), "ordinal urgency 0 = 0");
    check(state, nearlyEqual(ordinalUrgency(1), 25.0), "ordinal urgency 1 = 25");
    check(state, nearlyEqual(ordinalUrgency(2), 50.0), "ordinal urgency 2 = 50");
    check(state, nearlyEqual(ordinalUrgency(3), 75.0), "ordinal urgency 3 = 75");
    check(state, nearlyEqual(ordinalUrgency(4), 100.0), "ordinal urgency 4 = 100");
    check(state, std::isnan(ordinalUrgency(-1)) && std::isnan(ordinalUrgency(5)),
          "ordinal urgency di luar 0..4 = NaN");

    check(state, nearlyEqual(ordinalCost(0), 100.0), "ordinal cost 0 = 100");
    check(state, nearlyEqual(ordinalCost(1), 75.0), "ordinal cost 1 = 75");
    check(state, nearlyEqual(ordinalCost(2), 50.0), "ordinal cost 2 = 50");
    check(state, nearlyEqual(ordinalCost(3), 25.0), "ordinal cost 3 = 25");
    check(state, nearlyEqual(ordinalCost(4), 0.0), "ordinal cost 4 = 0");
    check(state, std::isnan(ordinalCost(-1)) && std::isnan(ordinalCost(5)),
          "ordinal cost di luar 0..4 = NaN");

    check(state, nearlyEqual(kM1WeightTotal, 1.0), "total bobot M1 = 100%");
}

void testPendapatan(TestState& state) {
    const long long values[11] = {
        0, 500000, 500001, 1000000, 1000001, 1500000,
        1500001, 2500000, 2500001, 4000000, 4000001};
    const double expected[11] = {
        100.0, 100.0, 80.0, 80.0, 60.0, 60.0, 40.0, 40.0, 20.0, 20.0, 0.0};
    for (int i = 0; i < 11; ++i) {
        check(state, nearlyEqual(scorePendapatan(values[i]).score, expected[i]),
              "pendapatan batas " + std::to_string(values[i]) + " = " +
                  std::to_string(static_cast<int>(expected[i])));
    }
    const ScoreResult negative = scorePendapatan(-1);
    check(state, negative.status == Status::INVALID && !negative.alasan.empty(),
          "pendapatan negatif = INVALID");
}

void testTanggungan(TestState& state) {
    const int values[8] = {0, 1, 2, 3, 4, 5, 6, 7};
    const double expected[8] = {20.0, 20.0, 40.0, 40.0, 70.0, 70.0, 100.0, 100.0};
    for (int i = 0; i < 8; ++i) {
        check(state, nearlyEqual(scoreTanggungan(values[i]).score, expected[i]),
              "tanggungan " + std::to_string(values[i]) + " = " +
                  std::to_string(static_cast<int>(expected[i])));
    }
    const ScoreResult negative = scoreTanggungan(-1);
    check(state, negative.status == Status::INVALID && !negative.alasan.empty(),
          "tanggungan negatif = INVALID");
}

void testKondisiRumah(TestState& state) {
    check(state, nearlyEqual(scoreKondisiRumah("PERMANEN_LAYAK").score, 20.0),
          "kondisi PERMANEN_LAYAK = 20");
    check(state, nearlyEqual(scoreKondisiRumah("SEDERHANA_SEMI_PERMANEN").score, 60.0),
          "kondisi SEDERHANA_SEMI_PERMANEN = 60");
    check(state, nearlyEqual(scoreKondisiRumah("TIDAK_LAYAK_DARURAT").score, 100.0),
          "kondisi TIDAK_LAYAK_DARURAT = 100");
    check(state, scoreKondisiRumah("").status == Status::DATA_INCOMPLETE,
          "kondisi kosong = DATA_INCOMPLETE");
    check(state, scoreKondisiRumah("RUMAH_ASAL").status == Status::INVALID,
          "kondisi tak dikenal = INVALID");
}

void testAset(TestState& state) {
    check(state, nearlyEqual(scoreAset("MEMADAI").score, 0.0), "aset MEMADAI = 0");
    check(state, nearlyEqual(scoreAset("TERBATAS").score, 50.0), "aset TERBATAS = 50");
    check(state, nearlyEqual(scoreAset("TIDAK_ADA").score, 100.0), "aset TIDAK_ADA = 100");
    check(state, scoreAset("").status == Status::DATA_INCOMPLETE,
          "aset kosong = DATA_INCOMPLETE");
    check(state, scoreAset("BANYAK").status == Status::INVALID,
          "aset tak dikenal = INVALID");
}

void testBantuan(TestState& state) {
    check(state, nearlyEqual(scoreBantuanSosial("MENERIMA").score, 100.0),
          "bantuan MENERIMA = 100");
    check(state, nearlyEqual(scoreBantuanSosial("TIDAK_MENERIMA").score, 0.0),
          "bantuan TIDAK_MENERIMA = 0");
    check(state, scoreBantuanSosial("TIDAK_DIKETAHUI").status == Status::DATA_INCOMPLETE,
          "bantuan TIDAK_DIKETAHUI = DATA_INCOMPLETE");
    check(state, scoreBantuanSosial("").status == Status::DATA_INCOMPLETE,
          "bantuan kosong = DATA_INCOMPLETE");
    check(state, scoreBantuanSosial("KADANG").status == Status::INVALID,
          "bantuan tak dikenal = INVALID");
}

void testManualCalculation(TestState& state) {
    const M1Result mid = calculateM1(makeValidCandidate());
    check(state, mid.status == Status::VALID, "manual: status VALID");
    check(state, nearlyEqual(mid.skor_pendapatan, 80.0), "manual: pendapatan 1.000.000 = 80");
    check(state, nearlyEqual(mid.skor_tanggungan, 40.0), "manual: tanggungan 2 = 40");
    check(state, nearlyEqual(mid.skor_rumah, 60.0), "manual: rumah sederhana = 60");
    check(state, nearlyEqual(mid.skor_aset, 50.0), "manual: aset terbatas = 50");
    check(state, nearlyEqual(mid.skor_bantuan, 100.0), "manual: bantuan menerima = 100");
    check(state, nearlyEqual(mid.skor_E, 67.5), "manual: E = 0.40*80+0.15*40+0.20*60+0.15*50+0.10*100 = 67.5");

    Candidate minimum = makeValidCandidate();
    minimum.pendapatan_per_kapita = 4000001;
    minimum.tanggungan = 0;
    minimum.kondisi_rumah = "PERMANEN_LAYAK";
    minimum.aset = "MEMADAI";
    minimum.bantuan_sosial = "TIDAK_MENERIMA";
    check(state, nearlyEqual(calculateM1(minimum).skor_E, 7.0),
          "manual: kombinasi skor minimum = 7.0");

    Candidate maximum = makeValidCandidate();
    maximum.pendapatan_per_kapita = 0;
    maximum.tanggungan = 6;
    maximum.kondisi_rumah = "TIDAK_LAYAK_DARURAT";
    maximum.aset = "TIDAK_ADA";
    maximum.bantuan_sosial = "MENERIMA";
    check(state, nearlyEqual(calculateM1(maximum).skor_E, 100.0),
          "manual: kombinasi skor maksimum = 100.0");
}

void testStatusHandling(TestState& state) {
    Candidate invalidAndIncomplete = makeValidCandidate();
    invalidAndIncomplete.pendapatan_per_kapita = -1;
    invalidAndIncomplete.bantuan_sosial = "TIDAK_DIKETAHUI";
    const M1Result precedence = calculateM1(invalidAndIncomplete);
    check(state, precedence.status == Status::INVALID,
          "status: INVALID mengalahkan DATA_INCOMPLETE");
    check(state, precedence.alasan.find("Pendapatan negatif") != std::string::npos &&
                    precedence.alasan.find("Bantuan sosial tidak diketahui") != std::string::npos,
          "status: kedua alasan tercatat");

    Candidate incomplete = makeValidCandidate();
    incomplete.bantuan_sosial = "TIDAK_DIKETAHUI";
    const M1Result incompleteResult = calculateM1(incomplete);
    check(state, incompleteResult.status == Status::DATA_INCOMPLETE,
          "status: bantuan tidak diketahui = DATA_INCOMPLETE");
    check(state, std::isnan(incompleteResult.skor_E),
          "status: DATA_INCOMPLETE tidak memakai skor 0");

    Candidate invalidCategory = makeValidCandidate();
    invalidCategory.kondisi_rumah = "RUMAH_ASAL";
    check(state, calculateM1(invalidCategory).status == Status::INVALID,
          "status: kategori tak dikenal = INVALID");

    Candidate incompleteApply = makeValidCandidate();
    incompleteApply.bantuan_sosial = "TIDAK_DIKETAHUI";
    std::string alasan;
    const bool appliedIncomplete = applyM1(incompleteApply, alasan);
    check(state, !appliedIncomplete && incompleteApply.status == Status::DATA_INCOMPLETE,
          "applyM1: DATA_INCOMPLETE dikembalikan false dan status diset");
    check(state, !alasan.empty() && incompleteApply.alasan_status == alasan,
          "applyM1: alasan status tersimpan");
    check(state, std::isnan(incompleteApply.skor_E), "applyM1: skor E INCOMPLETE = NaN");

    Candidate validApply = makeValidCandidate();
    const bool appliedValid = applyM1(validApply, alasan);
    check(state, appliedValid && alasan.empty(), "applyM1: VALID mengembalikan true");
    check(state, nearlyEqual(validApply.skor_E, 67.5) && validApply.status == Status::VALID,
          "applyM1: skor E dan status VALID");

    Candidate alreadyInvalid = makeValidCandidate();
    alreadyInvalid.status = Status::INVALID;
    applyM1(alreadyInvalid, alasan);
    check(state, alreadyInvalid.status == Status::INVALID,
          "applyM1: tidak menimpa status INVALID lain menjadi VALID");
}

void testDatasetIntegration(TestState& state) {
    LinkedList list;
    LoadResult loadResult;
    const bool loaded = loadCandidatesFromCsv("data/dataset_synthetic.csv", list, loadResult);
    check(state, loaded && list.count() == 30, "dataset: load 30 record");

    int validCount = 0;
    bool allValid = true;
    bool allInRange = true;
    bool aggregationConsistent = true;
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate original = node->data;
        Candidate scored = original;
        std::string alasan;
        const bool applied = applyM1(scored, alasan);
        if (!applied || scored.status != Status::VALID) {
            allValid = false;
        } else {
            ++validCount;
        }

        const ScoreResult pendapatan = scorePendapatan(original.pendapatan_per_kapita);
        const ScoreResult tanggungan = scoreTanggungan(original.tanggungan);
        const ScoreResult rumah = scoreKondisiRumah(original.kondisi_rumah);
        const ScoreResult aset = scoreAset(original.aset);
        const ScoreResult bantuan = scoreBantuanSosial(original.bantuan_sosial);
        const double expected = kM1WeightPendapatan * pendapatan.score +
                                kM1WeightTanggungan * tanggungan.score +
                                kM1WeightRumah * rumah.score +
                                kM1WeightAset * aset.score +
                                kM1WeightBantuan * bantuan.score;
        if (!nearlyEqual(expected, scored.skor_E)) {
            aggregationConsistent = false;
        }
        if (scored.skor_E < 0.0 - 1e-9 || scored.skor_E > 100.0 + 1e-9) {
            allInRange = false;
        }
    }

    check(state, allValid && validCount == 30, "dataset: seluruh 30 record E valid");
    check(state, allInRange, "dataset: skor E berada pada 0..100");
    check(state, aggregationConsistent, "dataset: agregasi E konsisten dengan bobot");
}

}  // namespace

int main() {
    TestState state;
    testGenericConversion(state);
    testPendapatan(state);
    testTanggungan(state);
    testKondisiRumah(state);
    testAset(state);
    testBantuan(state);
    testManualCalculation(state);
    testStatusHandling(state);
    testDatasetIntegration(state);
    std::cout << "\nRingkasan: " << state.passed << " PASS, " << state.failed << " FAIL\n";
    return state.failed == 0 ? 0 : 1;
}

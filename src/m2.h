#pragma once

#include "candidate.h"
#include "linked_list.h"

#include <string>
#include <vector>

struct M2ScoreResult {
    Status status = Status::VALID;
    double score = 0.0;
    std::string alasan;
};

struct WilayahScore {
    std::string wilayah;
    int frekuensi = 0;
    double skor = 0.0;
};

struct WilayahTable {
    std::vector<WilayahScore> entries;
    bool find(const std::string& wilayah, WilayahScore& out) const;
};

struct PResult {
    Status status = Status::VALID;
    double skor_ipk = 0.0;
    double skor_prestasi = 0.0;
    double skor_kontribusi = 0.0;
    double skor_P = 0.0;
    std::string alasan;
};

struct RResult {
    Status status = Status::VALID;
    int frekuensi_wilayah = 0;
    double skor_wilayah = 0.0;
    double skor_generasi = 0.0;
    double skor_belum_pernah = 0.0;
    double skor_R = 0.0;
    std::string alasan;
};

constexpr double kPWeightIpk = 0.40;
constexpr double kPWeightPrestasi = 0.40;
constexpr double kPWeightKontribusi = 0.20;
constexpr double kPWeightTotal = kPWeightIpk + kPWeightPrestasi + kPWeightKontribusi;

constexpr double kRWeightWilayah = 0.40;
constexpr double kRWeightGenerasi = 0.30;
constexpr double kRWeightBelum = 0.30;
constexpr double kRWeightTotal = kRWeightWilayah + kRWeightGenerasi + kRWeightBelum;

static_assert(kPWeightTotal > 0.999999 && kPWeightTotal < 1.000001,
              "Total bobot P harus 100%");
static_assert(kRWeightTotal > 0.999999 && kRWeightTotal < 1.000001,
              "Total bobot R harus 100%");

M2ScoreResult scoreIpk(double ipk);
M2ScoreResult scorePrestasi(const std::string& prestasi);
M2ScoreResult scoreKontribusi(const std::string& kontribusi);
M2ScoreResult scoreGenerasiPertama(const std::string& generasi);
M2ScoreResult scoreBelumPernahBeasiswa(const std::string& belumPernah);

double wilayahScoreForLevel(int totalLevels, int levelIndex);
WilayahTable buildWilayahTable(const LinkedList& list);

PResult calculateP(const Candidate& candidate);
RResult calculateR(const Candidate& candidate, const WilayahTable& table);

bool applyP(Candidate& candidate, std::string& alasan);
bool applyR(Candidate& candidate, const WilayahTable& table, std::string& alasan);

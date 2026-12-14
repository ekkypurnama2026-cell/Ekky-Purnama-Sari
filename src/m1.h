#pragma once

#include "candidate.h"

#include <string>

struct ScoreResult {
    Status status = Status::VALID;
    double score = 0.0;
    std::string alasan;
};

struct M1Result {
    Status status = Status::VALID;
    double skor_pendapatan = 0.0;
    double skor_tanggungan = 0.0;
    double skor_rumah = 0.0;
    double skor_aset = 0.0;
    double skor_bantuan = 0.0;
    double skor_E = 0.0;
    std::string alasan;
};

constexpr double kM1WeightPendapatan = 0.40;
constexpr double kM1WeightTanggungan = 0.15;
constexpr double kM1WeightRumah = 0.20;
constexpr double kM1WeightAset = 0.15;
constexpr double kM1WeightBantuan = 0.10;
constexpr double kM1WeightTotal = kM1WeightPendapatan + kM1WeightTanggungan +
                                  kM1WeightRumah + kM1WeightAset + kM1WeightBantuan;

static_assert(kM1WeightTotal > 0.999999 && kM1WeightTotal < 1.000001,
              "Total bobot M1 harus 100%");

double normalizeBenefit(double value, double min, double max);
double normalizeCost(double value, double min, double max);
double normalizeUrgency(double value, double min, double max);
double ordinalUrgency(int level);
double ordinalCost(int level);

ScoreResult scorePendapatan(long long pendapatan);
ScoreResult scoreTanggungan(int tanggungan);
ScoreResult scoreKondisiRumah(const std::string& kondisi);
ScoreResult scoreAset(const std::string& aset);
ScoreResult scoreBantuanSosial(const std::string& bantuan);

M1Result calculateM1(const Candidate& candidate);
bool applyM1(Candidate& candidate, std::string& alasan);

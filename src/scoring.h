#pragma once

#include "candidate.h"
#include "linked_list.h"

#include <string>

constexpr double kFinalWeightE = 0.50;
constexpr double kFinalWeightP = 0.30;
constexpr double kFinalWeightR = 0.20;
constexpr double kFinalWeightTotal = kFinalWeightE + kFinalWeightP + kFinalWeightR;

static_assert(kFinalWeightTotal > 0.999999 && kFinalWeightTotal < 1.000001,
              "Total bobot skor akhir harus 100%");

struct ScoreSummary {
    int total = 0;
    int valid = 0;
    int incomplete = 0;
    int invalid = 0;
};

Status classifyCandidate(const Candidate& candidate, std::string& alasan);
double calculateFinalScore(double e, double p, double r);
void resetScores(Candidate& candidate);
ScoreSummary computeScores(LinkedList& list);

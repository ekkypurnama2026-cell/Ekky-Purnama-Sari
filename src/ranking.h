#pragma once

#include "candidate.h"
#include "linked_list.h"

#include <iosfwd>
#include <vector>

constexpr double kScoreEpsilon = 1e-9;

bool morePriority(const Candidate& left, const Candidate& right);
void selectionSortByFinalScore(std::vector<Candidate>& candidates);
std::vector<Candidate> buildRanking(const LinkedList& list);
void displayRanking(const std::vector<Candidate>& ranking, std::ostream& out);
void displayExcluded(const LinkedList& list, std::ostream& out);

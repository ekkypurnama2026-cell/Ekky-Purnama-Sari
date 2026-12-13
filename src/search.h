#pragma once

#include "candidate.h"
#include "linked_list.h"

#include <string>
#include <vector>

std::vector<Candidate> linearSearchById(const LinkedList& list, int targetId);
std::vector<Candidate> linearSearchByWilayah(const LinkedList& list,
                                             const std::string& targetWilayah);

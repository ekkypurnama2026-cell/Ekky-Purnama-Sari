#pragma once

#include "linked_list.h"

#include <string>

struct LoadResult {
    bool success = false;
    int recordsLoaded = 0;
    int errorLine = 0;
    std::string errorMessage;
};

bool loadCandidatesFromCsv(const std::string& path, LinkedList& target, LoadResult& result);

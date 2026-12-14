#include "m2.h"

#include <cmath>
#include <limits>

namespace {

M2ScoreResult makeValid(double score) {
    return M2ScoreResult{Status::VALID, score, ""};
}

M2ScoreResult makeIncomplete(const std::string& alasan) {
    return M2ScoreResult{Status::DATA_INCOMPLETE, 0.0, alasan};
}

M2ScoreResult makeInvalid(const std::string& alasan) {
    return M2ScoreResult{Status::INVALID, 0.0, alasan};
}

void mergeStatus(Status& status, const M2ScoreResult& part, std::string& alasan) {
    if (part.status == Status::INVALID) {
        status = Status::INVALID;
    } else if (part.status == Status::DATA_INCOMPLETE && status != Status::INVALID) {
        status = Status::DATA_INCOMPLETE;
    }
    if (!part.alasan.empty()) {
        if (!alasan.empty()) {
            alasan += "; ";
        }
        alasan += part.alasan;
    }
}

void applyModuleStatus(Candidate& candidate, Status moduleStatus, const std::string& alasan) {
    if (moduleStatus == Status::INVALID) {
        candidate.status = Status::INVALID;
    } else if (moduleStatus == Status::DATA_INCOMPLETE && candidate.status == Status::VALID) {
        candidate.status = Status::DATA_INCOMPLETE;
    }
    if (!alasan.empty()) {
        if (!candidate.alasan_status.empty()) {
            candidate.alasan_status += "; ";
        }
        candidate.alasan_status += alasan;
    }
}

}  // namespace

M2ScoreResult scoreIpk(double ipk) {
    if (!std::isfinite(ipk) || ipk < 0.0 || ipk > 4.0) {
        return makeInvalid("IPK di luar rentang 0-4");
    }
    return makeValid(ipk / 4.0 * 100.0);
}

M2ScoreResult scorePrestasi(const std::string& prestasi) {
    if (prestasi.empty()) {
        return makeIncomplete("Prestasi nonakademik kosong");
    }
    if (prestasi == "TIDAK_ADA") {
        return makeValid(0.0);
    }
    if (prestasi == "INSTITUSI_PRODI") {
        return makeValid(25.0);
    }
    if (prestasi == "UNIVERSITAS_KABUPATEN") {
        return makeValid(50.0);
    }
    if (prestasi == "PROVINSI") {
        return makeValid(75.0);
    }
    if (prestasi == "NASIONAL_INTERNASIONAL") {
        return makeValid(100.0);
    }
    return makeInvalid("Kategori prestasi tidak dikenal: " + prestasi);
}

M2ScoreResult scoreKontribusi(const std::string& kontribusi) {
    if (kontribusi.empty()) {
        return makeIncomplete("Kontribusi/kegiatan kosong");
    }
    if (kontribusi == "RENDAH") {
        return makeValid(0.0);
    }
    if (kontribusi == "SEDANG") {
        return makeValid(50.0);
    }
    if (kontribusi == "TINGGI") {
        return makeValid(100.0);
    }
    return makeInvalid("Kategori kontribusi tidak dikenal: " + kontribusi);
}

M2ScoreResult scoreGenerasiPertama(const std::string& generasi) {
    if (generasi.empty()) {
        return makeIncomplete("Status generasi pertama kosong");
    }
    if (generasi == "TIDAK_DIKETAHUI") {
        return makeIncomplete("Status generasi pertama tidak diketahui");
    }
    if (generasi == "YA") {
        return makeValid(100.0);
    }
    if (generasi == "TIDAK") {
        return makeValid(0.0);
    }
    return makeInvalid("Kategori generasi pertama tidak dikenal: " + generasi);
}

M2ScoreResult scoreBelumPernahBeasiswa(const std::string& belumPernah) {
    if (belumPernah.empty()) {
        return makeIncomplete("Status riwayat beasiswa kosong");
    }
    if (belumPernah == "TIDAK_DIKETAHUI") {
        return makeIncomplete("Status riwayat beasiswa tidak diketahui");
    }
    if (belumPernah == "BELUM_PERNAH") {
        return makeValid(100.0);
    }
    if (belumPernah == "PERNAH") {
        return makeValid(0.0);
    }
    return makeInvalid("Kategori riwayat beasiswa tidak dikenal: " + belumPernah);
}

double wilayahScoreForLevel(int totalLevels, int levelIndex) {
    if (totalLevels <= 0 || levelIndex < 0 || levelIndex >= totalLevels) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    if (totalLevels == 1) {
        return 50.0;
    }
    if (totalLevels == 2) {
        return levelIndex == 0 ? 100.0 : 0.0;
    }
    const int lowCount = totalLevels / 3;
    const int highCount = totalLevels / 3;
    if (levelIndex < lowCount) {
        return 100.0;
    }
    if (levelIndex >= totalLevels - highCount) {
        return 0.0;
    }
    return 50.0;
}

bool WilayahTable::find(const std::string& wilayah, WilayahScore& out) const {
    for (std::size_t i = 0; i < entries.size(); ++i) {
        if (entries[i].wilayah == wilayah) {
            out = entries[i];
            return true;
        }
    }
    return false;
}

WilayahTable buildWilayahTable(const LinkedList& list) {
    std::vector<std::string> regions;
    std::vector<int> counts;

    const Node* node = list.head();
    while (node != nullptr) {
        const std::string& wilayah = node->data.wilayah;
        if (!wilayah.empty()) {
            bool found = false;
            for (std::size_t i = 0; i < regions.size(); ++i) {
                if (regions[i] == wilayah) {
                    ++counts[i];
                    found = true;
                    break;
                }
            }
            if (!found) {
                regions.push_back(wilayah);
                counts.push_back(1);
            }
        }
        node = node->next;
    }

    std::vector<int> levels;
    for (std::size_t i = 0; i < counts.size(); ++i) {
        bool found = false;
        for (std::size_t j = 0; j < levels.size(); ++j) {
            if (levels[j] == counts[i]) {
                found = true;
                break;
            }
        }
        if (!found) {
            levels.push_back(counts[i]);
        }
    }

    for (std::size_t i = 1; i < levels.size(); ++i) {
        const int key = levels[i];
        std::size_t j = i;
        while (j > 0 && levels[j - 1] > key) {
            levels[j] = levels[j - 1];
            --j;
        }
        levels[j] = key;
    }

    std::vector<double> levelScores(levels.size(), 0.0);
    for (std::size_t i = 0; i < levels.size(); ++i) {
        levelScores[i] = wilayahScoreForLevel(static_cast<int>(levels.size()),
                                              static_cast<int>(i));
    }

    WilayahTable table;
    for (std::size_t i = 0; i < regions.size(); ++i) {
        std::size_t levelIndex = 0;
        for (std::size_t j = 0; j < levels.size(); ++j) {
            if (levels[j] == counts[i]) {
                levelIndex = j;
                break;
            }
        }
        WilayahScore entry;
        entry.wilayah = regions[i];
        entry.frekuensi = counts[i];
        entry.skor = levelScores[levelIndex];
        table.entries.push_back(entry);
    }
    return table;
}

PResult calculateP(const Candidate& candidate) {
    PResult result;
    const M2ScoreResult ipk = scoreIpk(candidate.ipk);
    const M2ScoreResult prestasi = scorePrestasi(candidate.prestasi);
    const M2ScoreResult kontribusi = scoreKontribusi(candidate.kontribusi);

    Status status = Status::VALID;
    mergeStatus(status, ipk, result.alasan);
    mergeStatus(status, prestasi, result.alasan);
    mergeStatus(status, kontribusi, result.alasan);
    result.status = status;

    if (status != Status::VALID) {
        result.skor_ipk = std::numeric_limits<double>::quiet_NaN();
        result.skor_prestasi = std::numeric_limits<double>::quiet_NaN();
        result.skor_kontribusi = std::numeric_limits<double>::quiet_NaN();
        result.skor_P = std::numeric_limits<double>::quiet_NaN();
        return result;
    }

    result.skor_ipk = ipk.score;
    result.skor_prestasi = prestasi.score;
    result.skor_kontribusi = kontribusi.score;
    result.skor_P = kPWeightIpk * result.skor_ipk +
                    kPWeightPrestasi * result.skor_prestasi +
                    kPWeightKontribusi * result.skor_kontribusi;
    return result;
}

RResult calculateR(const Candidate& candidate, const WilayahTable& table) {
    RResult result;

    M2ScoreResult wilayah;
    if (candidate.wilayah.empty()) {
        wilayah = makeIncomplete("Wilayah kosong");
    } else {
        WilayahScore entry;
        if (!table.find(candidate.wilayah, entry)) {
            wilayah = makeInvalid("Wilayah tidak ditemukan pada tabel: " + candidate.wilayah);
        } else {
            wilayah.status = Status::VALID;
            wilayah.score = entry.skor;
            result.frekuensi_wilayah = entry.frekuensi;
        }
    }

    const M2ScoreResult generasi = scoreGenerasiPertama(candidate.generasi_pertama);
    const M2ScoreResult belum = scoreBelumPernahBeasiswa(candidate.belum_pernah_beasiswa);

    Status status = Status::VALID;
    mergeStatus(status, wilayah, result.alasan);
    mergeStatus(status, generasi, result.alasan);
    mergeStatus(status, belum, result.alasan);
    result.status = status;

    if (status != Status::VALID) {
        result.skor_wilayah = std::numeric_limits<double>::quiet_NaN();
        result.skor_generasi = std::numeric_limits<double>::quiet_NaN();
        result.skor_belum_pernah = std::numeric_limits<double>::quiet_NaN();
        result.skor_R = std::numeric_limits<double>::quiet_NaN();
        return result;
    }

    result.skor_wilayah = wilayah.score;
    result.skor_generasi = generasi.score;
    result.skor_belum_pernah = belum.score;
    result.skor_R = kRWeightWilayah * result.skor_wilayah +
                    kRWeightGenerasi * result.skor_generasi +
                    kRWeightBelum * result.skor_belum_pernah;
    return result;
}

bool applyP(Candidate& candidate, std::string& alasan) {
    const PResult result = calculateP(candidate);
    candidate.skor_ipk = result.skor_ipk;
    candidate.skor_prestasi = result.skor_prestasi;
    candidate.skor_kontribusi = result.skor_kontribusi;
    candidate.skor_P = result.skor_P;

    applyModuleStatus(candidate, result.status, result.alasan);
    if (result.status != Status::VALID) {
        alasan = result.alasan;
        return false;
    }
    return true;
}

bool applyR(Candidate& candidate, const WilayahTable& table, std::string& alasan) {
    const RResult result = calculateR(candidate, table);
    candidate.frekuensi_wilayah = result.frekuensi_wilayah;
    candidate.skor_wilayah = result.skor_wilayah;
    candidate.skor_generasi = result.skor_generasi;
    candidate.skor_belum_pernah = result.skor_belum_pernah;
    candidate.skor_R = result.skor_R;

    applyModuleStatus(candidate, result.status, result.alasan);
    if (result.status != Status::VALID) {
        alasan = result.alasan;
        return false;
    }
    return true;
}

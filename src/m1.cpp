#include "m1.h"

#include <cmath>
#include <limits>

namespace {

double notANumber() {
    return std::numeric_limits<double>::quiet_NaN();
}

Status mergeStatus(Status current, Status incoming) {
    if (current == Status::INVALID || incoming == Status::INVALID) {
        return Status::INVALID;
    }
    if (current == Status::DATA_INCOMPLETE || incoming == Status::DATA_INCOMPLETE) {
        return Status::DATA_INCOMPLETE;
    }
    return Status::VALID;
}

void appendReason(std::string& target, const std::string& reason) {
    if (reason.empty()) {
        return;
    }
    if (!target.empty()) {
        target += "; ";
    }
    target += reason;
}

ScoreResult validScore(double score) {
    ScoreResult result;
    result.status = Status::VALID;
    result.score = score;
    return result;
}

ScoreResult incompleteScore(const std::string& reason) {
    ScoreResult result;
    result.status = Status::DATA_INCOMPLETE;
    result.alasan = reason;
    return result;
}

ScoreResult invalidScore(const std::string& reason) {
    ScoreResult result;
    result.status = Status::INVALID;
    result.alasan = reason;
    return result;
}

}  // namespace

double normalizeBenefit(double value, double min, double max) {
    if (!std::isfinite(value) || !std::isfinite(min) || !std::isfinite(max)) {
        return notANumber();
    }
    if (max < min) {
        return notANumber();
    }
    if (max == min) {
        return 50.0;
    }
    return 100.0 * (value - min) / (max - min);
}

double normalizeCost(double value, double min, double max) {
    if (!std::isfinite(value) || !std::isfinite(min) || !std::isfinite(max)) {
        return notANumber();
    }
    if (max < min) {
        return notANumber();
    }
    if (max == min) {
        return 50.0;
    }
    return 100.0 * (max - value) / (max - min);
}

double normalizeUrgency(double value, double min, double max) {
    return normalizeBenefit(value, min, max);
}

double ordinalUrgency(int level) {
    static const double table[5] = {0.0, 25.0, 50.0, 75.0, 100.0};
    if (level < 0 || level > 4) {
        return notANumber();
    }
    return table[level];
}

double ordinalCost(int level) {
    static const double table[5] = {100.0, 75.0, 50.0, 25.0, 0.0};
    if (level < 0 || level > 4) {
        return notANumber();
    }
    return table[level];
}

ScoreResult scorePendapatan(long long pendapatan) {
    if (pendapatan < 0) {
        return invalidScore("Pendapatan negatif");
    }
    if (pendapatan <= 500000) {
        return validScore(100.0);
    }
    if (pendapatan <= 1000000) {
        return validScore(80.0);
    }
    if (pendapatan <= 1500000) {
        return validScore(60.0);
    }
    if (pendapatan <= 2500000) {
        return validScore(40.0);
    }
    if (pendapatan <= 4000000) {
        return validScore(20.0);
    }
    return validScore(0.0);
}

ScoreResult scoreTanggungan(int tanggungan) {
    if (tanggungan < 0) {
        return invalidScore("Tanggungan negatif");
    }
    if (tanggungan <= 1) {
        return validScore(20.0);
    }
    if (tanggungan <= 3) {
        return validScore(40.0);
    }
    if (tanggungan <= 5) {
        return validScore(70.0);
    }
    return validScore(100.0);
}

ScoreResult scoreKondisiRumah(const std::string& kondisi) {
    if (kondisi.empty()) {
        return incompleteScore("Kondisi rumah kosong");
    }
    if (kondisi == "PERMANEN_LAYAK") {
        return validScore(20.0);
    }
    if (kondisi == "SEDERHANA_SEMI_PERMANEN") {
        return validScore(60.0);
    }
    if (kondisi == "TIDAK_LAYAK_DARURAT") {
        return validScore(100.0);
    }
    return invalidScore("Kategori kondisi rumah tidak dikenal");
}

ScoreResult scoreAset(const std::string& aset) {
    if (aset.empty()) {
        return incompleteScore("Aset kosong");
    }
    if (aset == "MEMADAI") {
        return validScore(0.0);
    }
    if (aset == "TERBATAS") {
        return validScore(50.0);
    }
    if (aset == "TIDAK_ADA") {
        return validScore(100.0);
    }
    return invalidScore("Kategori aset tidak dikenal");
}

ScoreResult scoreBantuanSosial(const std::string& bantuan) {
    if (bantuan.empty()) {
        return incompleteScore("Bantuan sosial kosong");
    }
    if (bantuan == "MENERIMA") {
        return validScore(100.0);
    }
    if (bantuan == "TIDAK_MENERIMA") {
        return validScore(0.0);
    }
    if (bantuan == "TIDAK_DIKETAHUI") {
        return incompleteScore("Bantuan sosial tidak diketahui");
    }
    return invalidScore("Kategori bantuan tidak dikenal");
}

M1Result calculateM1(const Candidate& candidate) {
    const ScoreResult pendapatan = scorePendapatan(candidate.pendapatan_per_kapita);
    const ScoreResult tanggungan = scoreTanggungan(candidate.tanggungan);
    const ScoreResult rumah = scoreKondisiRumah(candidate.kondisi_rumah);
    const ScoreResult aset = scoreAset(candidate.aset);
    const ScoreResult bantuan = scoreBantuanSosial(candidate.bantuan_sosial);

    M1Result result;
    Status status = Status::VALID;
    const ScoreResult* parts[5] = {&pendapatan, &tanggungan, &rumah, &aset, &bantuan};
    for (const ScoreResult* part : parts) {
        status = mergeStatus(status, part->status);
        appendReason(result.alasan, part->alasan);
    }
    result.status = status;

    if (status != Status::VALID) {
        result.skor_pendapatan = notANumber();
        result.skor_tanggungan = notANumber();
        result.skor_rumah = notANumber();
        result.skor_aset = notANumber();
        result.skor_bantuan = notANumber();
        result.skor_E = notANumber();
        return result;
    }

    result.skor_pendapatan = pendapatan.score;
    result.skor_tanggungan = tanggungan.score;
    result.skor_rumah = rumah.score;
    result.skor_aset = aset.score;
    result.skor_bantuan = bantuan.score;
    result.skor_E = kM1WeightPendapatan * result.skor_pendapatan +
                    kM1WeightTanggungan * result.skor_tanggungan +
                    kM1WeightRumah * result.skor_rumah +
                    kM1WeightAset * result.skor_aset +
                    kM1WeightBantuan * result.skor_bantuan;
    return result;
}

bool applyM1(Candidate& candidate, std::string& alasan) {
    const M1Result result = calculateM1(candidate);
    candidate.skor_pendapatan = result.skor_pendapatan;
    candidate.skor_tanggungan = result.skor_tanggungan;
    candidate.skor_rumah = result.skor_rumah;
    candidate.skor_aset = result.skor_aset;
    candidate.skor_bantuan = result.skor_bantuan;
    candidate.skor_E = result.skor_E;

    if (result.status != Status::VALID) {
        candidate.status = result.status;
        candidate.alasan_status = result.alasan;
        alasan = result.alasan;
        return false;
    }

    alasan.clear();
    return true;
}

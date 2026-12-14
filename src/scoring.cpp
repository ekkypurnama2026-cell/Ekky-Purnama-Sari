#include "scoring.h"

#include "m1.h"
#include "m2.h"

#include <cmath>
#include <limits>

namespace {

void appendReason(std::string& target, const std::string& reason) {
    if (reason.empty()) {
        return;
    }
    if (!target.empty()) {
        target += "; ";
    }
    target += reason;
}

bool isKondisiRumah(const std::string& value) {
    return value == "PERMANEN_LAYAK" || value == "SEDERHANA_SEMI_PERMANEN" ||
           value == "TIDAK_LAYAK_DARURAT";
}

bool isAset(const std::string& value) {
    return value == "MEMADAI" || value == "TERBATAS" || value == "TIDAK_ADA";
}

bool isBantuan(const std::string& value) {
    return value == "MENERIMA" || value == "TIDAK_MENERIMA";
}

bool isPrestasi(const std::string& value) {
    return value == "TIDAK_ADA" || value == "INSTITUSI_PRODI" ||
           value == "UNIVERSITAS_KABUPATEN" || value == "PROVINSI" ||
           value == "NASIONAL_INTERNASIONAL";
}

bool isKontribusi(const std::string& value) {
    return value == "RENDAH" || value == "SEDANG" || value == "TINGGI";
}

bool isBoolean(const std::string& value) {
    return value == "YA" || value == "TIDAK";
}

bool isBelumPernah(const std::string& value) {
    return value == "BELUM_PERNAH" || value == "PERNAH";
}

void mergeModuleStatus(Status& status, Status partStatus, const std::string& partReason,
                       std::string& reasons) {
    if (partStatus == Status::INVALID) {
        status = Status::INVALID;
    } else if (partStatus == Status::DATA_INCOMPLETE && status != Status::INVALID) {
        status = Status::DATA_INCOMPLETE;
    }
    appendReason(reasons, partReason);
}

}  // namespace

Status classifyCandidate(const Candidate& candidate, std::string& alasan) {
    std::string invalidReason;
    std::string incompleteReason;

    if (candidate.id <= 0) {
        appendReason(invalidReason, "ID tidak sah");
    }
    if (candidate.nama.empty()) {
        appendReason(incompleteReason, "Nama kosong");
    }
    if (candidate.wilayah.empty()) {
        appendReason(incompleteReason, "Wilayah kosong");
    }

    if (candidate.pendapatan_per_kapita < 0) {
        appendReason(invalidReason, "Pendapatan negatif");
    }
    if (candidate.tanggungan < 0) {
        appendReason(invalidReason, "Tanggungan negatif");
    }

    if (candidate.kondisi_rumah.empty()) {
        appendReason(incompleteReason, "Kondisi rumah kosong");
    } else if (!isKondisiRumah(candidate.kondisi_rumah)) {
        appendReason(invalidReason, "Kategori kondisi rumah tidak dikenal");
    }

    if (candidate.aset.empty()) {
        appendReason(incompleteReason, "Aset kosong");
    } else if (!isAset(candidate.aset)) {
        appendReason(invalidReason, "Kategori aset tidak dikenal");
    }

    if (candidate.bantuan_sosial.empty() ||
        candidate.bantuan_sosial == "TIDAK_DIKETAHUI") {
        appendReason(incompleteReason, candidate.bantuan_sosial.empty()
                                           ? "Bantuan sosial kosong"
                                           : "Bantuan sosial tidak diketahui");
    } else if (!isBantuan(candidate.bantuan_sosial)) {
        appendReason(invalidReason, "Kategori bantuan tidak dikenal");
    }

    if (!std::isfinite(candidate.ipk)) {
        appendReason(invalidReason, "IPK tidak finite");
    } else if (candidate.ipk < 0.0 || candidate.ipk > 4.0) {
        appendReason(invalidReason, "IPK di luar 0..4");
    }

    if (candidate.prestasi.empty()) {
        appendReason(incompleteReason, "Prestasi kosong");
    } else if (!isPrestasi(candidate.prestasi)) {
        appendReason(invalidReason, "Kategori prestasi tidak dikenal");
    }

    if (candidate.kontribusi.empty()) {
        appendReason(incompleteReason, "Kontribusi kosong");
    } else if (!isKontribusi(candidate.kontribusi)) {
        appendReason(invalidReason, "Kategori kontribusi tidak dikenal");
    }

    if (candidate.generasi_pertama.empty() ||
        candidate.generasi_pertama == "TIDAK_DIKETAHUI") {
        appendReason(incompleteReason, candidate.generasi_pertama.empty()
                                           ? "Generasi pertama kosong"
                                           : "Generasi pertama tidak diketahui");
    } else if (!isBoolean(candidate.generasi_pertama)) {
        appendReason(invalidReason, "Nilai generasi pertama tidak dikenal");
    }

    if (candidate.belum_pernah_beasiswa.empty() ||
        candidate.belum_pernah_beasiswa == "TIDAK_DIKETAHUI") {
        appendReason(incompleteReason, candidate.belum_pernah_beasiswa.empty()
                                           ? "Status beasiswa kosong"
                                           : "Status beasiswa tidak diketahui");
    } else if (!isBelumPernah(candidate.belum_pernah_beasiswa)) {
        appendReason(invalidReason, "Nilai status beasiswa tidak dikenal");
    }

    if (candidate.data_origin.empty()) {
        appendReason(incompleteReason, "Asal data kosong");
    } else if (candidate.data_origin != "SYNTHETIC") {
        appendReason(invalidReason, "Data bukan SYNTHETIC");
    }

    if (!invalidReason.empty()) {
        alasan = invalidReason;
        return Status::INVALID;
    }
    if (!incompleteReason.empty()) {
        alasan = incompleteReason;
        return Status::DATA_INCOMPLETE;
    }
    alasan.clear();
    return Status::VALID;
}

double calculateFinalScore(double e, double p, double r) {
    return kFinalWeightE * e + kFinalWeightP * p + kFinalWeightR * r;
}

void resetScores(Candidate& candidate) {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    candidate.skor_pendapatan = nan;
    candidate.skor_tanggungan = nan;
    candidate.skor_rumah = nan;
    candidate.skor_aset = nan;
    candidate.skor_bantuan = nan;
    candidate.skor_ipk = nan;
    candidate.skor_prestasi = nan;
    candidate.skor_kontribusi = nan;
    candidate.skor_wilayah = nan;
    candidate.skor_generasi = nan;
    candidate.skor_belum_pernah = nan;
    candidate.skor_E = nan;
    candidate.skor_P = nan;
    candidate.skor_R = nan;
    candidate.skor_akhir = nan;
    candidate.frekuensi_wilayah = 0;
}

ScoreSummary computeScores(LinkedList& list) {
    ScoreSummary summary;
    summary.total = list.count();

    const WilayahTable table = buildWilayahTable(list);

    for (Node* node = list.head(); node != nullptr; node = node->next) {
        Candidate& candidate = node->data;

        std::string statusReason;
        const Status classified = classifyCandidate(candidate, statusReason);
        if (classified != Status::VALID) {
            candidate.status = classified;
            candidate.alasan_status = statusReason;
            resetScores(candidate);
            if (classified == Status::DATA_INCOMPLETE) {
                ++summary.incomplete;
            } else {
                ++summary.invalid;
            }
            continue;
        }

        const M1Result m1 = calculateM1(candidate);
        const PResult p = calculateP(candidate);
        const RResult r = calculateR(candidate, table);

        Status merged = Status::VALID;
        std::string mergedReason;
        mergeModuleStatus(merged, m1.status, m1.alasan, mergedReason);
        mergeModuleStatus(merged, p.status, p.alasan, mergedReason);
        mergeModuleStatus(merged, r.status, r.alasan, mergedReason);

        if (merged != Status::VALID) {
            candidate.status = merged;
            candidate.alasan_status = mergedReason;
            resetScores(candidate);
            if (merged == Status::DATA_INCOMPLETE) {
                ++summary.incomplete;
            } else {
                ++summary.invalid;
            }
            continue;
        }

        candidate.skor_pendapatan = m1.skor_pendapatan;
        candidate.skor_tanggungan = m1.skor_tanggungan;
        candidate.skor_rumah = m1.skor_rumah;
        candidate.skor_aset = m1.skor_aset;
        candidate.skor_bantuan = m1.skor_bantuan;
        candidate.skor_E = m1.skor_E;
        candidate.skor_ipk = p.skor_ipk;
        candidate.skor_prestasi = p.skor_prestasi;
        candidate.skor_kontribusi = p.skor_kontribusi;
        candidate.skor_P = p.skor_P;
        candidate.frekuensi_wilayah = r.frekuensi_wilayah;
        candidate.skor_wilayah = r.skor_wilayah;
        candidate.skor_generasi = r.skor_generasi;
        candidate.skor_belum_pernah = r.skor_belum_pernah;
        candidate.skor_R = r.skor_R;
        candidate.skor_akhir = calculateFinalScore(candidate.skor_E, candidate.skor_P,
                                                   candidate.skor_R);
        candidate.status = Status::VALID;
        candidate.alasan_status.clear();
        ++summary.valid;
    }

    return summary;
}

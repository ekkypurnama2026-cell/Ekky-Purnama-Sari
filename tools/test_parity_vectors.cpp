#include "candidate.h"
#include "m1.h"
#include "m2.h"
#include "ranking.h"
#include "scoring.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

std::string scoreText(double value) {
    if (!std::isfinite(value)) {
        return "-";
    }
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

Candidate baseRecord(int id) {
    Candidate candidate;
    candidate.id = id;
    candidate.nama = "Calon-V" + std::to_string(id);
    candidate.wilayah = "REGION_04";
    candidate.pendapatan_per_kapita = 500001;
    candidate.tanggungan = 2;
    candidate.kondisi_rumah = "SEDERHANA_SEMI_PERMANEN";
    candidate.aset = "TERBATAS";
    candidate.bantuan_sosial = "TIDAK_MENERIMA";
    candidate.ipk = 3.50;
    candidate.prestasi = "PROVINSI";
    candidate.kontribusi = "SEDANG";
    candidate.generasi_pertama = "TIDAK";
    candidate.belum_pernah_beasiswa = "PERNAH";
    candidate.data_origin = "SYNTHETIC";
    candidate.seed = 42;
    return candidate;
}

std::string vectorResult(const Candidate& candidate) {
    std::string reason;
    const Status status = classifyCandidate(candidate, reason);
    if (status != Status::VALID) {
        return std::to_string(candidate.id) + "|" + statusToString(status) + "|-|-|-|-|-";
    }
    LinkedList single;
    Candidate copy = candidate;
    single.insert(copy);
    const WilayahTable table = buildWilayahTable(single);
    const M1Result m1 = calculateM1(candidate);
    const PResult p = calculateP(candidate);
    const RResult r = calculateR(candidate, table);
    const double final = calculateFinalScore(m1.skor_E, p.skor_P, r.skor_R);
    return std::to_string(candidate.id) + "|VALID|" + scoreText(m1.skor_E) + "|" +
           scoreText(p.skor_P) + "|" + scoreText(r.skor_R) + "|" + scoreText(final) + "|-";
}

}  // namespace

int main() {
    std::vector<Candidate> vectors;

    Candidate v1 = baseRecord(101);
    vectors.push_back(v1);

    Candidate v2 = baseRecord(102);
    v2.bantuan_sosial = "TIDAK_DIKETAHUI";
    vectors.push_back(v2);

    Candidate v3 = baseRecord(103);
    v3.ipk = 4.50;
    vectors.push_back(v3);

    Candidate v4 = baseRecord(104);
    v4.prestasi = "KABUPATEN_TIDAK_DIKENAL";
    vectors.push_back(v4);

    Candidate v5 = baseRecord(105);
    v5.pendapatan_per_kapita = -1;
    v5.bantuan_sosial = "TIDAK_DIKETAHUI";
    vectors.push_back(v5);

    Candidate v6 = baseRecord(106);
    v6.pendapatan_per_kapita = 500000;
    v6.tanggungan = 6;
    v6.kondisi_rumah = "TIDAK_LAYAK_DARURAT";
    v6.aset = "TIDAK_ADA";
    v6.bantuan_sosial = "MENERIMA";
    v6.ipk = 4.0;
    v6.prestasi = "NASIONAL_INTERNASIONAL";
    v6.kontribusi = "TINGGI";
    v6.generasi_pertama = "YA";
    v6.belum_pernah_beasiswa = "BELUM_PERNAH";
    vectors.push_back(v6);

    Candidate v7 = baseRecord(107);
    v7.ipk = 0.0;
    v7.prestasi = "TIDAK_ADA";
    v7.kontribusi = "RENDAH";
    vectors.push_back(v7);

    Candidate v8 = baseRecord(108);
    v8.pendapatan_per_kapita = 4000001;
    vectors.push_back(v8);

    Candidate v9 = baseRecord(109);
    v9.kondisi_rumah = "PERMANEN_LAYAK";
    v9.aset = "MEMADAI";
    v9.prestasi = "INSTITUSI_PRODI";
    vectors.push_back(v9);

    Candidate v10 = baseRecord(110);
    v10.pendapatan_per_kapita = 0;
    v10.ipk = 1.0;
    v10.tanggungan = 0;
    vectors.push_back(v10);

    for (const Candidate& candidate : vectors) {
        std::cout << vectorResult(candidate) << '\n';
    }

    std::cout << "WILAYAH_LEVELS " << wilayahScoreForLevel(1, 0) << ' '
              << wilayahScoreForLevel(2, 0) << ' ' << wilayahScoreForLevel(2, 1) << ' '
              << wilayahScoreForLevel(3, 0) << ' ' << wilayahScoreForLevel(3, 1) << ' '
              << wilayahScoreForLevel(3, 2) << ' ' << wilayahScoreForLevel(6, 0) << ' '
              << wilayahScoreForLevel(6, 2) << ' ' << wilayahScoreForLevel(6, 5) << '\n';

    return 0;
}

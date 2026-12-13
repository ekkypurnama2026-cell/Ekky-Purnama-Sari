#include "csv_loader.h"
#include "linked_list.h"
#include "ranking.h"
#include "search.h"

#include <iostream>
#include <string>
#include <vector>

namespace {

Candidate makeDemoCandidate(int id, double finalScore, double economicScore) {
    Candidate candidate;
    candidate.id = id;
    candidate.nama = "Demo-" + std::to_string(id);
    candidate.wilayah = (id % 2 == 0) ? "REGION_02" : "REGION_01";
    candidate.pendapatan_per_kapita = static_cast<long long>(id) * 250000;
    candidate.tanggungan = id % 4;
    candidate.kondisi_rumah = "SEDERHANA_SEMI_PERMANEN";
    candidate.aset = "TERBATAS";
    candidate.bantuan_sosial = "MENERIMA";
    candidate.ipk = 3.00;
    candidate.prestasi = "INSTITUSI_PRODI";
    candidate.kontribusi = "SEDANG";
    candidate.generasi_pertama = "YA";
    candidate.belum_pernah_beasiswa = "BELUM_PERNAH";
    candidate.data_origin = "SYNTHETIC";
    candidate.seed = 42;
    candidate.skor_E = economicScore;
    candidate.skor_P = 60.0;
    candidate.skor_R = 50.0;
    candidate.skor_akhir = finalScore;
    candidate.status = Status::VALID;
    return candidate;
}

LinkedList buildDemoList() {
    LinkedList list;
    list.insert(makeDemoCandidate(1, 80.0, 70.0));
    list.insert(makeDemoCandidate(2, 95.0, 80.0));
    list.insert(makeDemoCandidate(3, 80.0, 90.0));
    list.insert(makeDemoCandidate(4, 80.0000000005, 10.0));
    list.insert(makeDemoCandidate(5, 95.0, 85.0));
    list.insert(makeDemoCandidate(6, 70.0, 100.0));
    return list;
}

void showRanking(const LinkedList& list, std::ostream& out) {
    out << "[call] showRanking\n";
    out << "[call] buildRanking\n";
    const std::vector<Candidate> ranking = buildRanking(list);
    out << "[return] buildRanking\n";
    displayRanking(ranking, out);
    out << "[return] showRanking\n";
}

void showSearch(const LinkedList& list, std::ostream& out) {
    out << "[call] showSearch\n";
    const std::vector<Candidate> byId = linearSearchById(list, 3);
    const std::vector<Candidate> byRegion = linearSearchByWilayah(list, "REGION_02");
    const std::vector<Candidate> notFound = linearSearchById(list, 99);

    out << "Cari ID 3: " << byId.size() << " hasil\n";
    out << "Cari REGION_02: " << byRegion.size() << " hasil\n";
    out << "Cari ID 99: " << notFound.size() << " hasil\n";
    out << "[return] showSearch\n";
}

int mainMenu(const std::string& csvPath, std::ostream& out) {
    out << "[call] mainMenu\n";

    LinkedList dataset;
    LoadResult loadResult;
    const bool loaded = loadCandidatesFromCsv(csvPath, dataset, loadResult);
    out << "Dataset utama: " << loadResult.recordsLoaded << " record, load "
        << (loaded ? "PASS" : "FAIL") << "\n";
    if (!loaded) {
        out << "Error baris " << loadResult.errorLine << ": " << loadResult.errorMessage << "\n";
        out << "[return] mainMenu\n";
        return 1;
    }

    out << "Data demo algoritma memakai skor eksplisit, bukan skor resmi dataset.\n";
    LinkedList demo = buildDemoList();
    showRanking(demo, out);
    showSearch(demo, out);

    out << "[return] mainMenu\n";
    return 0;
}

}  // namespace

int main() {
    return mainMenu("data/dataset_synthetic.csv", std::cout);
}

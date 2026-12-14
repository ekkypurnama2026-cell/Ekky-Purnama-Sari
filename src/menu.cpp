#include "menu.h"

#include "candidate.h"
#include "csv_loader.h"
#include "history_stack.h"
#include "linked_list.h"
#include "ranking.h"
#include "scoring.h"
#include "search.h"

#include <cmath>
#include <cctype>
#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

std::string trim(const std::string& text) {
    std::size_t begin = 0;
    while (begin < text.size() && std::isspace(static_cast<unsigned char>(text[begin])) != 0) {
        ++begin;
    }
    std::size_t end = text.size();
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1])) != 0) {
        --end;
    }
    return text.substr(begin, end - begin);
}

bool readLine(std::istream& in, std::string& line) {
    if (!std::getline(in, line)) {
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return true;
}

bool readNonEmpty(std::istream& in, std::ostream& out, const std::string& prompt,
                  std::string& value) {
    while (true) {
        out << prompt;
        std::string line;
        if (!readLine(in, line)) {
            return false;
        }
        value = trim(line);
        if (!value.empty()) {
            return true;
        }
        out << "Input tidak boleh kosong.\n";
    }
}

bool readIntValue(std::istream& in, std::ostream& out, const std::string& prompt, int& value) {
    while (true) {
        out << prompt;
        std::string line;
        if (!readLine(in, line)) {
            return false;
        }
        const std::string text = trim(line);
        if (text.empty()) {
            out << "Input tidak boleh kosong.\n";
            continue;
        }
        try {
            std::size_t consumed = 0;
            const long long parsed = std::stoll(text, &consumed);
            if (consumed == text.size() &&
                parsed >= std::numeric_limits<int>::min() &&
                parsed <= std::numeric_limits<int>::max()) {
                value = static_cast<int>(parsed);
                return true;
            }
        } catch (const std::exception&) {
        }
        out << "Input harus berupa angka.\n";
    }
}

bool readLongLongValue(std::istream& in, std::ostream& out, const std::string& prompt,
                       long long& value) {
    while (true) {
        out << prompt;
        std::string line;
        if (!readLine(in, line)) {
            return false;
        }
        const std::string text = trim(line);
        if (text.empty()) {
            out << "Input tidak boleh kosong.\n";
            continue;
        }
        try {
            std::size_t consumed = 0;
            const long long parsed = std::stoll(text, &consumed);
            if (consumed == text.size()) {
                value = parsed;
                return true;
            }
        } catch (const std::exception&) {
        }
        out << "Input harus berupa angka.\n";
    }
}

bool readDoubleValue(std::istream& in, std::ostream& out, const std::string& prompt,
                     double& value) {
    while (true) {
        out << prompt;
        std::string line;
        if (!readLine(in, line)) {
            return false;
        }
        const std::string text = trim(line);
        if (text.empty()) {
            out << "Input tidak boleh kosong.\n";
            continue;
        }
        try {
            std::size_t consumed = 0;
            const double parsed = std::stod(text, &consumed);
            if (consumed == text.size() && std::isfinite(parsed)) {
                value = parsed;
                return true;
            }
        } catch (const std::exception&) {
        }
        out << "Input harus berupa angka.\n";
    }
}

bool readCategory(std::istream& in, std::ostream& out, const std::string& prompt,
                  const std::vector<std::string>& allowed, std::string& value) {
    while (true) {
        out << prompt << " [";
        for (std::size_t i = 0; i < allowed.size(); ++i) {
            out << allowed[i];
            if (i + 1 < allowed.size()) {
                out << ", ";
            }
        }
        out << "]: ";
        std::string line;
        if (!readLine(in, line)) {
            return false;
        }
        const std::string text = trim(line);
        if (text.empty()) {
            out << "Input tidak boleh kosong.\n";
            continue;
        }
        for (std::size_t i = 0; i < allowed.size(); ++i) {
            if (text == allowed[i]) {
                value = text;
                return true;
            }
        }
        out << "Nilai tidak dikenal.\n";
    }
}

bool readYesNo(std::istream& in, std::ostream& out, const std::string& prompt, bool& value) {
    while (true) {
        out << prompt;
        std::string line;
        if (!readLine(in, line)) {
            return false;
        }
        const std::string text = trim(line);
        if (text == "y" || text == "Y" || text == "ya" || text == "YA") {
            value = true;
            return true;
        }
        if (text == "t" || text == "T" || text == "tidak" || text == "TIDAK") {
            value = false;
            return true;
        }
        out << "Jawab y atau t.\n";
    }
}

std::string scoreText(double value) {
    if (!std::isfinite(value)) {
        return "-";
    }
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

void displayAllRecords(const LinkedList& list, std::ostream& out) {
    if (list.empty()) {
        out << "List kosong.\n";
        return;
    }
    out << "ID | Nama | Wilayah | Pendapatan | Tanggungan | IPK | Status | E | P | R | S\n";
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& candidate = node->data;
        out << candidate.id << " | " << candidate.nama << " | " << candidate.wilayah << " | "
            << candidate.pendapatan_per_kapita << " | " << candidate.tanggungan << " | "
            << scoreText(candidate.ipk) << " | " << statusToString(candidate.status) << " | "
            << scoreText(candidate.skor_E) << " | " << scoreText(candidate.skor_P) << " | "
            << scoreText(candidate.skor_R) << " | " << scoreText(candidate.skor_akhir) << "\n";
        if (!candidate.alasan_status.empty()) {
            out << "  Alasan: " << candidate.alasan_status << "\n";
        }
    }
}

void displayCandidateDetail(const Candidate& candidate, std::ostream& out) {
    out << "ID " << candidate.id << " | " << candidate.nama << " | " << candidate.wilayah
        << "\n";
    out << "  Status: " << statusToString(candidate.status) << "\n";
    if (!candidate.alasan_status.empty()) {
        out << "  Alasan: " << candidate.alasan_status << "\n";
    }
    out << "  Skor E: " << scoreText(candidate.skor_E)
        << " | P: " << scoreText(candidate.skor_P)
        << " | R: " << scoreText(candidate.skor_R)
        << " | S: " << scoreText(candidate.skor_akhir) << "\n";
}

void pushHistory(HistoryStack& history, const HistoryEntry& entry, std::ostream& out) {
    if (!history.push(entry)) {
        out << "Riwayat penuh; aksi terbaru tidak tercatat.\n";
    }
}

void printMenu(std::ostream& out) {
    out << "\n=== Menu K01 Penerima Beasiswa ===\n";
    out << "1. Tampil semua record\n";
    out << "2. Tambah record\n";
    out << "3. Ubah record\n";
    out << "4. Hapus record\n";
    out << "5. Hitung skor E/P/R/S\n";
    out << "6. Ranking\n";
    out << "7. Cari\n";
    out << "8. Riwayat/undo\n";
    out << "9. Simpan CSV\n";
    out << "10. Muat CSV\n";
    out << "11. Keluar\n";
}

bool promptCandidate(std::istream& in, std::ostream& out, Candidate& candidate, bool includeId,
                     const LinkedList& list) {
    if (includeId) {
        while (true) {
            int id = 0;
            if (!readIntValue(in, out, "ID: ", id)) {
                return false;
            }
            if (id <= 0) {
                out << "ID harus lebih dari 0.\n";
                continue;
            }
            if (list.idExists(id)) {
                out << "ID sudah dipakai.\n";
                continue;
            }
            candidate.id = id;
            break;
        }
    }

    if (!readNonEmpty(in, out, "Nama: ", candidate.nama)) {
        return false;
    }
    if (!readNonEmpty(in, out, "Wilayah: ", candidate.wilayah)) {
        return false;
    }

    while (true) {
        if (!readLongLongValue(in, out, "Pendapatan per kapita: ",
                               candidate.pendapatan_per_kapita)) {
            return false;
        }
        if (candidate.pendapatan_per_kapita >= 0) {
            break;
        }
        out << "Pendapatan tidak boleh negatif.\n";
    }

    while (true) {
        int tanggungan = 0;
        if (!readIntValue(in, out, "Tanggungan: ", tanggungan)) {
            return false;
        }
        if (tanggungan >= 0) {
            candidate.tanggungan = tanggungan;
            break;
        }
        out << "Tanggungan tidak boleh negatif.\n";
    }

    const std::vector<std::string> kondisi = {
        "PERMANEN_LAYAK", "SEDERHANA_SEMI_PERMANEN", "TIDAK_LAYAK_DARURAT"};
    const std::vector<std::string> aset = {"MEMADAI", "TERBATAS", "TIDAK_ADA"};
    const std::vector<std::string> bantuan = {"MENERIMA", "TIDAK_MENERIMA",
                                             "TIDAK_DIKETAHUI"};
    const std::vector<std::string> prestasi = {
        "TIDAK_ADA", "INSTITUSI_PRODI", "UNIVERSITAS_KABUPATEN", "PROVINSI",
        "NASIONAL_INTERNASIONAL"};
    const std::vector<std::string> kontribusi = {"RENDAH", "SEDANG", "TINGGI"};
    const std::vector<std::string> booleanValues = {"YA", "TIDAK", "TIDAK_DIKETAHUI"};
    const std::vector<std::string> belumPernah = {"BELUM_PERNAH", "PERNAH",
                                                  "TIDAK_DIKETAHUI"};

    if (!readCategory(in, out, "Kondisi rumah", kondisi, candidate.kondisi_rumah)) {
        return false;
    }
    if (!readCategory(in, out, "Aset", aset, candidate.aset)) {
        return false;
    }
    if (!readCategory(in, out, "Bantuan sosial", bantuan, candidate.bantuan_sosial)) {
        return false;
    }

    while (true) {
        if (!readDoubleValue(in, out, "IPK: ", candidate.ipk)) {
            return false;
        }
        if (candidate.ipk >= 0.0 && candidate.ipk <= 4.0) {
            break;
        }
        out << "IPK harus berada pada 0..4.\n";
    }

    if (!readCategory(in, out, "Prestasi", prestasi, candidate.prestasi)) {
        return false;
    }
    if (!readCategory(in, out, "Kontribusi", kontribusi, candidate.kontribusi)) {
        return false;
    }
    if (!readCategory(in, out, "Generasi pertama", booleanValues,
                      candidate.generasi_pertama)) {
        return false;
    }
    if (!readCategory(in, out, "Belum pernah beasiswa", belumPernah,
                      candidate.belum_pernah_beasiswa)) {
        return false;
    }

    candidate.data_origin = "SYNTHETIC";
    candidate.seed = 42;
    candidate.status = Status::VALID;
    candidate.alasan_status.clear();
    resetScores(candidate);
    return true;
}

void addRecord(std::istream& in, std::ostream& out, LinkedList& list, HistoryStack& history) {
    out << "Tambah record.\n";
    Candidate candidate;
    if (!promptCandidate(in, out, candidate, true, list)) {
        out << "Penambahan dibatalkan.\n";
        return;
    }
    if (!list.insert(candidate)) {
        out << "Gagal menambahkan record.\n";
        return;
    }
    HistoryEntry entry;
    entry.aksi = "TAMBAH";
    entry.detail = "ID " + std::to_string(candidate.id);
    entry.hasSnapshot = true;
    entry.snapshot = candidate;
    pushHistory(history, entry, out);
    out << "Record ditambahkan.\n";
}

void editRecord(std::istream& in, std::ostream& out, LinkedList& list, HistoryStack& history) {
    if (list.empty()) {
        out << "List kosong; tidak ada record untuk diubah.\n";
        return;
    }
    int id = 0;
    if (!readIntValue(in, out, "ID yang diubah: ", id)) {
        return;
    }
    const Node* node = list.findById(id);
    if (node == nullptr) {
        out << "ID tidak ditemukan.\n";
        return;
    }
    const Candidate old = node->data;
    Candidate updated = old;
    out << "Masukkan data baru (ID tetap " << id << ").\n";
    if (!promptCandidate(in, out, updated, false, list)) {
        out << "Perubahan dibatalkan.\n";
        return;
    }
    updated.id = id;
    if (!list.updateById(id, updated)) {
        out << "Gagal mengubah record.\n";
        return;
    }
    HistoryEntry entry;
    entry.aksi = "UBAH";
    entry.detail = "ID " + std::to_string(id);
    entry.hasSnapshot = true;
    entry.snapshot = old;
    pushHistory(history, entry, out);
    out << "Record diubah.\n";
}

void deleteRecord(std::istream& in, std::ostream& out, LinkedList& list, HistoryStack& history) {
    if (list.empty()) {
        out << "List kosong; tidak ada record untuk dihapus.\n";
        return;
    }
    int id = 0;
    if (!readIntValue(in, out, "ID yang dihapus: ", id)) {
        return;
    }
    const Node* node = list.findById(id);
    if (node == nullptr) {
        out << "ID tidak ditemukan.\n";
        return;
    }
    const Candidate old = node->data;
    bool confirmed = false;
    if (!readYesNo(in, out, "Hapus ID " + std::to_string(id) + "? (y/t): ", confirmed)) {
        return;
    }
    if (!confirmed) {
        out << "Penghapusan dibatalkan.\n";
        return;
    }
    if (!list.removeById(id)) {
        out << "Gagal menghapus record.\n";
        return;
    }
    HistoryEntry entry;
    entry.aksi = "HAPUS";
    entry.detail = "ID " + std::to_string(id);
    entry.hasSnapshot = true;
    entry.snapshot = old;
    pushHistory(history, entry, out);
    out << "Record dihapus.\n";
}

void computeMenu(std::ostream& out, LinkedList& list, HistoryStack& history) {
    const ScoreSummary summary = computeScores(list);
    out << "Hitung skor selesai: total=" << summary.total << ", VALID=" << summary.valid
        << ", DATA_INCOMPLETE=" << summary.incomplete << ", INVALID=" << summary.invalid
        << ".\n";
    displayAllRecords(list, out);
    HistoryEntry entry;
    entry.aksi = "HITUNG";
    entry.detail = "VALID=" + std::to_string(summary.valid) +
                   ", INCOMPLETE=" + std::to_string(summary.incomplete) +
                   ", INVALID=" + std::to_string(summary.invalid);
    pushHistory(history, entry, out);
}

void rankingMenu(std::ostream& out, LinkedList& list) {
    if (list.empty()) {
        out << "Ranking kosong: list kosong.\n";
        return;
    }
    computeScores(list);
    const std::vector<Candidate> ranking = buildRanking(list);
    displayRanking(ranking, out);
    displayExcluded(list, out);
}

void searchMenu(std::istream& in, std::ostream& out, LinkedList& list) {
    if (list.empty()) {
        out << "List kosong; tidak ada data untuk dicari.\n";
        return;
    }
    out << "Cari berdasarkan: 1. ID, 2. Wilayah\n";
    int mode = 0;
    if (!readIntValue(in, out, "Pilihan pencarian: ", mode)) {
        return;
    }
    computeScores(list);
    std::vector<Candidate> results;
    if (mode == 1) {
        int id = 0;
        if (!readIntValue(in, out, "ID: ", id)) {
            return;
        }
        results = linearSearchById(list, id);
    } else if (mode == 2) {
        std::string wilayah;
        if (!readNonEmpty(in, out, "Wilayah: ", wilayah)) {
            return;
        }
        results = linearSearchByWilayah(list, wilayah);
    } else {
        out << "Pilihan pencarian tidak valid.\n";
        return;
    }

    if (results.empty()) {
        out << "Hasil pencarian kosong.\n";
        return;
    }
    out << "Hasil pencarian: " << results.size() << " record.\n";
    for (const Candidate& candidate : results) {
        displayCandidateDetail(candidate, out);
    }
}

bool undoEntry(LinkedList& list, const HistoryEntry& entry, std::string& message) {
    if (!entry.hasSnapshot) {
        message = "Aksi terakhir tidak memiliki snapshot.";
        return false;
    }
    if (entry.aksi == "TAMBAH") {
        if (list.removeById(entry.snapshot.id)) {
            message = "Penambahan dibatalkan.";
            return true;
        }
        message = "Record tambahan tidak ditemukan.";
        return false;
    }
    if (entry.aksi == "UBAH") {
        if (list.updateById(entry.snapshot.id, entry.snapshot)) {
            message = "Perubahan dibatalkan.";
            return true;
        }
        message = "Record yang diubah tidak ditemukan.";
        return false;
    }
    if (entry.aksi == "HAPUS") {
        if (list.insert(entry.snapshot)) {
            message = "Penghapusan dibatalkan.";
            return true;
        }
        message = "Gagal mengembalikan record yang dihapus.";
        return false;
    }
    message = "Aksi tidak mendukung undo.";
    return false;
}

void historyMenu(std::istream& in, std::ostream& out, LinkedList& list, HistoryStack& history) {
    const std::vector<HistoryEntry> entries = history.toVector();
    if (entries.empty()) {
        out << "Riwayat kosong.\n";
        return;
    }
    out << "Riwayat (lama -> baru):\n";
    for (std::size_t i = 0; i < entries.size(); ++i) {
        out << i + 1 << ". " << entries[i].aksi << " - " << entries[i].detail;
        if (entries[i].hasSnapshot) {
            out << " [snapshot ID " << entries[i].snapshot.id << "]";
        }
        out << "\n";
    }

    HistoryEntry top;
    if (!history.peek(top) || !top.hasSnapshot) {
        out << "Aksi terakhir tidak mendukung undo.\n";
        return;
    }

    bool confirmed = false;
    if (!readYesNo(in, out, "Undo aksi terakhir? (y/t): ", confirmed)) {
        return;
    }
    if (!confirmed) {
        return;
    }

    HistoryEntry entry;
    history.pop(entry);
    std::string message;
    undoEntry(list, entry, message);
    out << message << "\n";
    HistoryEntry undo;
    undo.aksi = "UNDO";
    undo.detail = "membatalkan " + entry.aksi;
    pushHistory(history, undo, out);
}

void saveMenu(std::istream& in, std::ostream& out, const LinkedList& list, HistoryStack& history) {
    std::string path;
    if (!readNonEmpty(in, out, "Path CSV simpan: ", path)) {
        return;
    }
    SaveResult result;
    if (!saveCandidatesToCsv(path, list, result)) {
        out << "Gagal menyimpan: " << result.errorMessage << "\n";
        return;
    }
    HistoryEntry entry;
    entry.aksi = "SIMPAN";
    entry.detail = path + " (" + std::to_string(result.recordsSaved) + " record)";
    pushHistory(history, entry, out);
    out << "CSV berhasil disimpan: " << result.recordsSaved << " record.\n";
}

void loadMenu(std::istream& in, std::ostream& out, LinkedList& list, HistoryStack& history) {
    std::string path;
    if (!readNonEmpty(in, out, "Path CSV muat: ", path)) {
        return;
    }
    LinkedList loaded;
    LoadResult result;
    if (!loadCandidatesFromCsv(path, loaded, result)) {
        out << "Gagal memuat baris " << result.errorLine << ": " << result.errorMessage << "\n";
        return;
    }
    list = std::move(loaded);
    const ScoreSummary summary = computeScores(list);
    HistoryEntry entry;
    entry.aksi = "MUAT";
    entry.detail = path + " (" + std::to_string(result.recordsLoaded) + " record)";
    pushHistory(history, entry, out);
    out << "CSV berhasil dimuat: " << result.recordsLoaded << " record, VALID="
        << summary.valid << ".\n";
}

}  // namespace

int runApplication(std::istream& in, std::ostream& out, const std::string& datasetPath) {
    LinkedList list;
    HistoryStack history;

    LoadResult initial;
    if (loadCandidatesFromCsv(datasetPath, list, initial)) {
        const ScoreSummary summary = computeScores(list);
        out << "Dataset awal dimuat: " << initial.recordsLoaded << " record, VALID="
            << summary.valid << ".\n";
    } else {
        out << "Dataset awal gagal dimuat: baris " << initial.errorLine << ": "
            << initial.errorMessage << "\n";
        out << "Aplikasi berjalan dengan list kosong.\n";
    }

    bool running = true;
    while (running) {
        printMenu(out);
        int choice = 0;
        if (!readIntValue(in, out, "Pilihan: ", choice)) {
            out << "EOF terdeteksi. Keluar.\n";
            break;
        }
        switch (choice) {
            case 1:
                displayAllRecords(list, out);
                break;
            case 2:
                addRecord(in, out, list, history);
                break;
            case 3:
                editRecord(in, out, list, history);
                break;
            case 4:
                deleteRecord(in, out, list, history);
                break;
            case 5:
                computeMenu(out, list, history);
                break;
            case 6:
                rankingMenu(out, list);
                break;
            case 7:
                searchMenu(in, out, list);
                break;
            case 8:
                historyMenu(in, out, list, history);
                break;
            case 9:
                saveMenu(in, out, list, history);
                break;
            case 10:
                loadMenu(in, out, list, history);
                break;
            case 11:
                out << "Keluar.\n";
                running = false;
                break;
            default:
                out << "Pilihan di luar menu.\n";
                break;
        }
    }
    return 0;
}

#include "csv_loader.h"

#include <cctype>
#include <cmath>
#include <exception>
#include <fstream>
#include <limits>
#include <utility>
#include <vector>

namespace {

const char* kHeader =
    "id,nama,wilayah,pendapatan_per_kapita,tanggungan,kondisi_rumah,aset,bantuan_sosial,"
    "ipk,prestasi,kontribusi,generasi_pertama,belum_pernah_beasiswa,data_origin,seed";
const std::size_t kFieldCount = 15;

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

bool parseCsvLine(const std::string& line, std::vector<std::string>& fields, std::string& error) {
    fields.clear();
    std::string field;
    bool inQuotes = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    field.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                field.push_back(ch);
            }
        } else {
            if (ch == ',') {
                fields.push_back(trim(field));
                field.clear();
            } else if (ch == '"') {
                if (!field.empty()) {
                    error = "Kutip tidak valid";
                    return false;
                }
                inQuotes = true;
            } else {
                field.push_back(ch);
            }
        }
    }
    if (inQuotes) {
        error = "Kutip tidak ditutup";
        return false;
    }
    fields.push_back(trim(field));
    return true;
}

std::string escapeCsvField(const std::string& value) {
    bool needsQuotes = false;
    for (char ch : value) {
        if (ch == ',' || ch == '"' || ch == '\n' || ch == '\r') {
            needsQuotes = true;
            break;
        }
    }
    if (!needsQuotes) {
        return value;
    }
    std::string escaped = "\"";
    for (char ch : value) {
        if (ch == '"') {
            escaped += "\"\"";
        } else {
            escaped.push_back(ch);
        }
    }
    escaped += "\"";
    return escaped;
}

bool parseLongLong(const std::string& text, long long& value) {
    if (text.empty()) {
        return false;
    }
    try {
        std::size_t consumed = 0;
        const long long parsed = std::stoll(text, &consumed);
        if (consumed != text.size()) {
            return false;
        }
        value = parsed;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parseInt(const std::string& text, int& value) {
    long long parsed = 0;
    if (!parseLongLong(text, parsed)) {
        return false;
    }
    if (parsed < std::numeric_limits<int>::min() ||
        parsed > std::numeric_limits<int>::max()) {
        return false;
    }
    value = static_cast<int>(parsed);
    return true;
}

bool parseDouble(const std::string& text, double& value) {
    if (text.empty()) {
        return false;
    }
    try {
        std::size_t consumed = 0;
        const double parsed = std::stod(text, &consumed);
        if (consumed != text.size() || !std::isfinite(parsed)) {
            return false;
        }
        value = parsed;
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool categoryAllowed(const std::string& value, const std::vector<std::string>& allowed) {
    for (const std::string& item : allowed) {
        if (value == item) {
            return true;
        }
    }
    return false;
}

bool containsId(const std::vector<int>& ids, int id) {
    for (int value : ids) {
        if (value == id) {
            return true;
        }
    }
    return false;
}

bool fail(LoadResult& result, int line, const std::string& message) {
    result.success = false;
    result.errorLine = line;
    result.errorMessage = message;
    return false;
}

std::string formatDouble(double value) {
    std::string text = std::to_string(value);
    while (text.size() > 1 && text.find('.') != std::string::npos && text.back() == '0') {
        text.pop_back();
    }
    if (!text.empty() && text.back() == '.') {
        text.push_back('0');
    }
    return text;
}

}  // namespace

bool loadCandidatesFromCsv(const std::string& path, LinkedList& target, LoadResult& result) {
    result = LoadResult{};

    std::ifstream input(path);
    if (!input.is_open()) {
        result.errorMessage = "File tidak dapat dibuka: " + path;
        return false;
    }

    std::string line;
    if (!std::getline(input, line)) {
        return fail(result, 1, "File kosong");
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    if (trim(line) != kHeader) {
        return fail(result, 1, "Header CSV tidak sesuai");
    }

    const std::vector<std::string> kondisiRumah = {
        "PERMANEN_LAYAK", "SEDERHANA_SEMI_PERMANEN", "TIDAK_LAYAK_DARURAT"};
    const std::vector<std::string> aset = {"MEMADAI", "TERBATAS", "TIDAK_ADA"};
    const std::vector<std::string> bantuan = {"MENERIMA", "TIDAK_MENERIMA", "TIDAK_DIKETAHUI"};
    const std::vector<std::string> prestasi = {
        "TIDAK_ADA", "INSTITUSI_PRODI", "UNIVERSITAS_KABUPATEN", "PROVINSI",
        "NASIONAL_INTERNASIONAL"};
    const std::vector<std::string> kontribusi = {"RENDAH", "SEDANG", "TINGGI"};
    const std::vector<std::string> booleanValues = {"YA", "TIDAK", "TIDAK_DIKETAHUI"};
    const std::vector<std::string> belumPernahValues = {"BELUM_PERNAH", "PERNAH",
                                                        "TIDAK_DIKETAHUI"};

    std::vector<Candidate> parsed;
    std::vector<int> seenIds;
    int lineNumber = 1;

    while (std::getline(input, line)) {
        ++lineNumber;
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (trim(line).empty()) {
            return fail(result, lineNumber, "Baris kosong");
        }

        std::vector<std::string> fields;
        std::string parseError;
        if (!parseCsvLine(line, fields, parseError)) {
            return fail(result, lineNumber, parseError);
        }
        if (fields.size() != kFieldCount) {
            return fail(result, lineNumber,
                        "Jumlah field " + std::to_string(fields.size()) + ", seharusnya 15");
        }

        Candidate candidate;
        long long id = 0;
        if (!parseLongLong(fields[0], id) || id <= 0 ||
            id > std::numeric_limits<int>::max()) {
            return fail(result, lineNumber, "ID tidak valid");
        }
        candidate.id = static_cast<int>(id);
        if (containsId(seenIds, candidate.id)) {
            return fail(result, lineNumber, "ID duplikat: " + fields[0]);
        }

        candidate.nama = fields[1];
        candidate.wilayah = fields[2];
        if (candidate.nama.empty() || candidate.wilayah.empty()) {
            return fail(result, lineNumber, "Nama atau wilayah kosong");
        }

        long long income = 0;
        if (!parseLongLong(fields[3], income) || income < 0) {
            return fail(result, lineNumber, "pendapatan_per_kapita tidak valid");
        }
        candidate.pendapatan_per_kapita = income;

        int dependents = 0;
        if (!parseInt(fields[4], dependents) || dependents < 0) {
            return fail(result, lineNumber, "tanggungan tidak valid");
        }
        candidate.tanggungan = dependents;

        candidate.kondisi_rumah = fields[5];
        if (!categoryAllowed(candidate.kondisi_rumah, kondisiRumah)) {
            return fail(result, lineNumber, "kondisi_rumah tidak dikenal");
        }

        candidate.aset = fields[6];
        if (!categoryAllowed(candidate.aset, aset)) {
            return fail(result, lineNumber, "aset tidak dikenal");
        }

        candidate.bantuan_sosial = fields[7];
        if (!categoryAllowed(candidate.bantuan_sosial, bantuan)) {
            return fail(result, lineNumber, "bantuan_sosial tidak dikenal");
        }

        double ipk = 0.0;
        if (!parseDouble(fields[8], ipk) || ipk < 0.0 || ipk > 4.0) {
            return fail(result, lineNumber, "IPK tidak valid");
        }
        candidate.ipk = ipk;

        candidate.prestasi = fields[9];
        if (!categoryAllowed(candidate.prestasi, prestasi)) {
            return fail(result, lineNumber, "prestasi tidak dikenal");
        }

        candidate.kontribusi = fields[10];
        if (!categoryAllowed(candidate.kontribusi, kontribusi)) {
            return fail(result, lineNumber, "kontribusi tidak dikenal");
        }

        candidate.generasi_pertama = fields[11];
        if (!categoryAllowed(candidate.generasi_pertama, booleanValues)) {
            return fail(result, lineNumber, "generasi_pertama tidak dikenal");
        }

        candidate.belum_pernah_beasiswa = fields[12];
        if (!categoryAllowed(candidate.belum_pernah_beasiswa, belumPernahValues)) {
            return fail(result, lineNumber, "belum_pernah_beasiswa tidak dikenal");
        }

        candidate.data_origin = fields[13];
        if (candidate.data_origin != "SYNTHETIC") {
            return fail(result, lineNumber, "data_origin harus SYNTHETIC");
        }

        int seed = 0;
        if (!parseInt(fields[14], seed) || seed < 0) {
            return fail(result, lineNumber, "seed tidak valid");
        }
        candidate.seed = seed;

        candidate.status = Status::VALID;
        candidate.alasan_status.clear();

        parsed.push_back(candidate);
        seenIds.push_back(candidate.id);
    }

    if (input.bad()) {
        return fail(result, lineNumber, "Gagal membaca file");
    }
    if (parsed.empty()) {
        return fail(result, 2, "Tidak ada record data");
    }

    LinkedList loaded;
    for (const Candidate& candidate : parsed) {
        if (!loaded.insert(candidate)) {
            result.errorMessage = "Gagal memasukkan record ke linked list";
            return false;
        }
    }

    target = std::move(loaded);
    result.success = true;
    result.recordsLoaded = static_cast<int>(parsed.size());
    result.errorLine = 0;
    result.errorMessage.clear();
    return true;
}

bool saveCandidatesToCsv(const std::string& path, const LinkedList& source, SaveResult& result) {
    result = SaveResult{};

    std::ofstream output(path);
    if (!output.is_open()) {
        result.errorMessage = "File tidak dapat dibuka untuk ditulis: " + path;
        return false;
    }

    output << kHeader << '\n';
    if (!output.good()) {
        result.errorMessage = "Gagal menulis header CSV";
        return false;
    }

    for (const Node* node = source.head(); node != nullptr; node = node->next) {
        const Candidate& c = node->data;
        output << escapeCsvField(std::to_string(c.id)) << ','
               << escapeCsvField(c.nama) << ','
               << escapeCsvField(c.wilayah) << ','
               << escapeCsvField(std::to_string(c.pendapatan_per_kapita)) << ','
               << escapeCsvField(std::to_string(c.tanggungan)) << ','
               << escapeCsvField(c.kondisi_rumah) << ','
               << escapeCsvField(c.aset) << ','
               << escapeCsvField(c.bantuan_sosial) << ','
               << escapeCsvField(formatDouble(c.ipk)) << ','
               << escapeCsvField(c.prestasi) << ','
               << escapeCsvField(c.kontribusi) << ','
               << escapeCsvField(c.generasi_pertama) << ','
               << escapeCsvField(c.belum_pernah_beasiswa) << ','
               << escapeCsvField(c.data_origin) << ','
               << escapeCsvField(std::to_string(c.seed)) << '\n';
        if (!output.good()) {
            result.errorMessage = "Gagal menulis record CSV";
            return false;
        }
        ++result.recordsSaved;
    }

    output.flush();
    if (!output.good()) {
        result.errorMessage = "Gagal menyelesaikan penulisan CSV";
        return false;
    }

    result.success = true;
    return true;
}

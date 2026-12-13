#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

struct Record {
    int id;
    std::string nama;
    std::string wilayah;
    long long pendapatan;
    int tanggungan;
    std::string kondisi_rumah;
    std::string aset;
    std::string bantuan;
    double ipk;
    std::string prestasi;
    std::string kontribusi;
    std::string generasi;
    std::string belum;
    std::string data_origin;
    unsigned int seed;
};

static std::string paddedId(int id) {
    std::ostringstream out;
    out << "Calon-" << std::setw(2) << std::setfill('0') << id;
    return out.str();
}

static bool inList(const std::string& value, const std::vector<std::string>& values) {
    for (const std::string& item : values) {
        if (item == value) {
            return true;
        }
    }
    return false;
}

static void addUnique(std::vector<std::string>& values, const std::string& value) {
    if (!inList(value, values)) {
        values.push_back(value);
    }
}

static int weightedPick(std::mt19937& rng, const std::vector<int>& weights) {
    std::discrete_distribution<int> dist(weights.begin(), weights.end());
    return dist(rng);
}

static int incomeTier(long long income) {
    if (income <= 1000000) {
        return 0;
    }
    if (income <= 2500000) {
        return 1;
    }
    return 2;
}

static int incomeBandIndex(long long income) {
    if (income <= 500000) {
        return 0;
    }
    if (income <= 1000000) {
        return 1;
    }
    if (income <= 1500000) {
        return 2;
    }
    if (income <= 2500000) {
        return 3;
    }
    if (income <= 4000000) {
        return 4;
    }
    return 5;
}

static long long baseIncome(const std::string& wilayah) {
    if (wilayah == "REGION_01") {
        return 1100000;
    }
    if (wilayah == "REGION_02") {
        return 1800000;
    }
    if (wilayah == "REGION_03") {
        return 700000;
    }
    if (wilayah == "REGION_04") {
        return 2600000;
    }
    if (wilayah == "REGION_05") {
        return 450000;
    }
    return 3800000;
}

static long long randomIncome(std::mt19937& rng, const std::string& wilayah) {
    std::uniform_real_distribution<double> factor(0.80, 1.20);
    const double raw = static_cast<double>(baseIncome(wilayah)) * factor(rng);
    long long rounded = static_cast<long long>(std::llround(raw / 50000.0)) * 50000;
    if (rounded < 0) {
        rounded = 0;
    }
    return rounded;
}

static int pickTanggungan(std::mt19937& rng, int tier) {
    std::vector<int> weights;
    if (tier == 0) {
        weights = {5, 10, 15, 20, 20, 15, 10, 5};
    } else if (tier == 1) {
        weights = {15, 20, 20, 15, 10, 8, 7, 5};
    } else {
        weights = {30, 25, 20, 12, 6, 4, 2, 1};
    }
    return weightedPick(rng, weights);
}

static std::string pickKondisi(std::mt19937& rng, int tier) {
    const std::vector<std::string> values = {
        "PERMANEN_LAYAK", "SEDERHANA_SEMI_PERMANEN", "TIDAK_LAYAK_DARURAT"};
    std::vector<int> weights;
    if (tier == 0) {
        weights = {10, 35, 55};
    } else if (tier == 1) {
        weights = {35, 45, 20};
    } else {
        weights = {70, 25, 5};
    }
    return values[static_cast<std::size_t>(weightedPick(rng, weights))];
}

static std::string pickAset(std::mt19937& rng, int tier) {
    const std::vector<std::string> values = {"MEMADAI", "TERBATAS", "TIDAK_ADA"};
    std::vector<int> weights;
    if (tier == 0) {
        weights = {10, 35, 55};
    } else if (tier == 1) {
        weights = {30, 45, 25};
    } else {
        weights = {60, 35, 5};
    }
    return values[static_cast<std::size_t>(weightedPick(rng, weights))];
}

static std::string pickBantuan(std::mt19937& rng, int tier) {
    const std::vector<std::string> values = {"MENERIMA", "TIDAK_MENERIMA"};
    std::vector<int> weights;
    if (tier == 0) {
        weights = {70, 30};
    } else if (tier == 1) {
        weights = {35, 65};
    } else {
        weights = {10, 90};
    }
    return values[static_cast<std::size_t>(weightedPick(rng, weights))];
}

static double randomIpk(std::mt19937& rng) {
    std::normal_distribution<double> dist(3.0, 0.55);
    double value = dist(rng);
    value = std::clamp(value, 0.0, 4.0);
    return std::round(value * 100.0) / 100.0;
}

static std::string pickPrestasi(std::mt19937& rng, double ipk) {
    const std::vector<std::string> values = {
        "TIDAK_ADA", "INSTITUSI_PRODI", "UNIVERSITAS_KABUPATEN", "PROVINSI",
        "NASIONAL_INTERNASIONAL"};
    std::vector<int> weights;
    if (ipk < 2.5) {
        weights = {40, 30, 20, 8, 2};
    } else if (ipk < 3.25) {
        weights = {20, 30, 30, 15, 5};
    } else {
        weights = {5, 15, 30, 30, 20};
    }
    return values[static_cast<std::size_t>(weightedPick(rng, weights))];
}

static std::string pickKontribusi(std::mt19937& rng, const std::string& prestasi) {
    const std::vector<std::string> values = {"RENDAH", "SEDANG", "TINGGI"};
    const std::vector<std::string> levels = {
        "TIDAK_ADA", "INSTITUSI_PRODI", "UNIVERSITAS_KABUPATEN", "PROVINSI",
        "NASIONAL_INTERNASIONAL"};
    int level = 0;
    for (std::size_t i = 0; i < levels.size(); ++i) {
        if (levels[i] == prestasi) {
            level = static_cast<int>(i);
            break;
        }
    }
    std::vector<int> weights;
    if (level == 0) {
        weights = {60, 30, 10};
    } else if (level == 1) {
        weights = {35, 45, 20};
    } else if (level == 2) {
        weights = {20, 45, 35};
    } else {
        weights = {10, 35, 55};
    }
    return values[static_cast<std::size_t>(weightedPick(rng, weights))];
}

static std::string pickGenerasi(std::mt19937& rng, int tier) {
    const std::vector<std::string> values = {"YA", "TIDAK"};
    std::vector<int> weights;
    if (tier == 0) {
        weights = {70, 30};
    } else if (tier == 1) {
        weights = {45, 55};
    } else {
        weights = {20, 80};
    }
    return values[static_cast<std::size_t>(weightedPick(rng, weights))];
}

static std::string pickBelum(std::mt19937& rng, const std::string& generasi) {
    const std::vector<std::string> values = {"BELUM_PERNAH", "PERNAH"};
    std::vector<int> weights;
    if (generasi == "YA") {
        weights = {65, 35};
    } else {
        weights = {40, 60};
    }
    return values[static_cast<std::size_t>(weightedPick(rng, weights))];
}

static bool sameTieFields(const Record& a, const Record& b) {
    return a.wilayah == b.wilayah && a.pendapatan == b.pendapatan &&
           a.tanggungan == b.tanggungan && a.kondisi_rumah == b.kondisi_rumah &&
           a.aset == b.aset && a.bantuan == b.bantuan && a.ipk == b.ipk &&
           a.prestasi == b.prestasi && a.kontribusi == b.kontribusi &&
           a.generasi == b.generasi && a.belum == b.belum &&
           a.data_origin == b.data_origin && a.seed == b.seed;
}

static bool validateRecords(const std::vector<Record>& records, unsigned int seed,
                            std::string& error) {
    if (records.size() != 30) {
        error = "jumlah record bukan 30";
        return false;
    }

    const std::vector<std::string> kondisiValues = {
        "PERMANEN_LAYAK", "SEDERHANA_SEMI_PERMANEN", "TIDAK_LAYAK_DARURAT"};
    const std::vector<std::string> asetValues = {"MEMADAI", "TERBATAS", "TIDAK_ADA"};
    const std::vector<std::string> bantuanValues = {"MENERIMA", "TIDAK_MENERIMA"};
    const std::vector<std::string> prestasiValues = {
        "TIDAK_ADA", "INSTITUSI_PRODI", "UNIVERSITAS_KABUPATEN", "PROVINSI",
        "NASIONAL_INTERNASIONAL"};
    const std::vector<std::string> kontribusiValues = {"RENDAH", "SEDANG", "TINGGI"};
    const std::vector<std::string> generasiValues = {"YA", "TIDAK"};
    const std::vector<std::string> belumValues = {"BELUM_PERNAH", "PERNAH"};

    std::vector<bool> seen(31, false);
    std::vector<bool> incomeBands(6, false);
    std::vector<std::string> regionSeen;
    std::vector<std::string> kondisiSeen;
    std::vector<std::string> asetSeen;
    std::vector<std::string> bantuanSeen;
    std::vector<std::string> prestasiSeen;
    std::vector<std::string> kontribusiSeen;
    std::vector<std::string> generasiSeen;
    std::vector<std::string> belumSeen;

    for (const Record& record : records) {
        if (record.id < 1 || record.id > 30) {
            error = "ID di luar 1..30";
            return false;
        }
        if (seen[static_cast<std::size_t>(record.id)]) {
            error = "ID duplikat";
            return false;
        }
        seen[static_cast<std::size_t>(record.id)] = true;

        if (record.nama.empty() || record.wilayah.empty()) {
            error = "nama atau wilayah kosong";
            return false;
        }
        if (record.pendapatan < 0 || record.tanggungan < 0) {
            error = "nilai negatif";
            return false;
        }
        if (record.ipk < 0.0 || record.ipk > 4.0) {
            error = "IPK di luar 0..4";
            return false;
        }
        if (!inList(record.kondisi_rumah, kondisiValues) ||
            !inList(record.aset, asetValues) ||
            !inList(record.bantuan, bantuanValues) ||
            !inList(record.prestasi, prestasiValues) ||
            !inList(record.kontribusi, kontribusiValues) ||
            !inList(record.generasi, generasiValues) ||
            !inList(record.belum, belumValues)) {
            error = "kategori tidak dikenal";
            return false;
        }
        if (record.data_origin != "SYNTHETIC") {
            error = "data_origin bukan SYNTHETIC";
            return false;
        }
        if (record.seed != seed) {
            error = "nilai seed tidak konsisten";
            return false;
        }

        incomeBands[static_cast<std::size_t>(incomeBandIndex(record.pendapatan))] = true;
        addUnique(regionSeen, record.wilayah);
        addUnique(kondisiSeen, record.kondisi_rumah);
        addUnique(asetSeen, record.aset);
        addUnique(bantuanSeen, record.bantuan);
        addUnique(prestasiSeen, record.prestasi);
        addUnique(kontribusiSeen, record.kontribusi);
        addUnique(generasiSeen, record.generasi);
        addUnique(belumSeen, record.belum);
    }

    for (bool band : incomeBands) {
        if (!band) {
            error = "tidak semua pita pendapatan terwakili";
            return false;
        }
    }
    if (regionSeen.size() != 6 || kondisiSeen.size() != 3 || asetSeen.size() != 3 ||
        bantuanSeen.size() != 2 || prestasiSeen.size() != 5 ||
        kontribusiSeen.size() != 3 || generasiSeen.size() != 2 || belumSeen.size() != 2) {
        error = "cakupan kategori tidak lengkap";
        return false;
    }
    if (!sameTieFields(records[10], records[11])) {
        error = "pasangan tie tidak identik";
        return false;
    }
    return true;
}

static bool writeCsv(const std::vector<Record>& records, const std::filesystem::path& path) {
    std::ofstream out(path);
    if (!out) {
        return false;
    }
    out << "id,nama,wilayah,pendapatan_per_kapita,tanggungan,kondisi_rumah,aset,"
           "bantuan_sosial,ipk,prestasi,kontribusi,generasi_pertama,"
           "belum_pernah_beasiswa,data_origin,seed\n";
    for (const Record& record : records) {
        out << record.id << ',' << record.nama << ',' << record.wilayah << ','
            << record.pendapatan << ',' << record.tanggungan << ','
            << record.kondisi_rumah << ',' << record.aset << ',' << record.bantuan << ','
            << std::fixed << std::setprecision(2) << record.ipk << ','
            << record.prestasi << ',' << record.kontribusi << ',' << record.generasi << ','
            << record.belum << ',' << record.data_origin << ',' << record.seed << '\n';
    }
    out.close();
    return out.good();
}

static void printSummary(const std::vector<Record>& records, const std::filesystem::path& path,
                         unsigned int seed) {
    const std::vector<std::string> regions = {
        "REGION_01", "REGION_02", "REGION_03", "REGION_04", "REGION_05", "REGION_06"};
    std::cout << "Generated records: " << records.size() << "\n";
    std::cout << "Unique IDs: 30\n";
    std::cout << "Seed: " << seed << "\n";
    std::cout << "Output: " << path.string() << "\n";
    std::cout << "Region counts:";
    for (const std::string& region : regions) {
        int count = 0;
        for (const Record& record : records) {
            if (record.wilayah == region) {
                ++count;
            }
        }
        std::cout << ' ' << region << '=' << count;
    }
    std::cout << "\n";

    int bands[6] = {0, 0, 0, 0, 0, 0};
    for (const Record& record : records) {
        ++bands[incomeBandIndex(record.pendapatan)];
    }
    std::cout << "Income band counts:"
              << " <=500000=" << bands[0]
              << " 500001-1000000=" << bands[1]
              << " 1000001-1500000=" << bands[2]
              << " 1500001-2500000=" << bands[3]
              << " 2500001-4000000=" << bands[4]
              << " >4000000=" << bands[5] << "\n";
    std::cout << "Tie pair: ID 11 dan ID 12 memiliki indikator identik\n";
    std::cout << "Validation: PASS\n";
}

int main(int argc, char** argv) {
    unsigned int seed = 42;
    std::filesystem::path outputPath = "data/dataset_synthetic.csv";

    if (argc >= 2) {
        try {
            seed = static_cast<unsigned int>(std::stoul(argv[1]));
        } catch (const std::exception&) {
            std::cerr << "Seed tidak valid\n";
            return 1;
        }
    }
    if (argc >= 3) {
        outputPath = argv[2];
    }

    if (outputPath.has_parent_path()) {
        std::filesystem::create_directories(outputPath.parent_path());
    }

    std::mt19937 rng(seed);

    std::vector<std::string> regionPool;
    const auto addRegion = [&regionPool](const std::string& region, int count) {
        for (int i = 0; i < count; ++i) {
            regionPool.push_back(region);
        }
    };
    addRegion("REGION_01", 9);
    addRegion("REGION_02", 7);
    addRegion("REGION_03", 5);
    addRegion("REGION_04", 4);
    addRegion("REGION_05", 3);
    addRegion("REGION_06", 2);
    std::shuffle(regionPool.begin(), regionPool.end(), rng);

    std::vector<std::string> remaining;
    int reserved = 0;
    for (const std::string& region : regionPool) {
        if (region == "REGION_01" && reserved < 2) {
            ++reserved;
            continue;
        }
        remaining.push_back(region);
    }

    std::vector<std::string> wilayah(30);
    std::size_t remainingIndex = 0;
    for (int i = 0; i < 30; ++i) {
        if (i == 10 || i == 11) {
            wilayah[static_cast<std::size_t>(i)] = "REGION_01";
        } else {
            wilayah[static_cast<std::size_t>(i)] = remaining[remainingIndex];
            ++remainingIndex;
        }
    }

    const std::vector<long long> incomeBoundary = {
        500000, 500001, 1000000, 1000001, 1500000, 1500001, 2500000, 2500001, 4000000, 4000001};
    const std::vector<int> tanggunganPlan = {0, 1, 2, 3, 4, 5, 6, 2, 3, 4};
    const std::vector<std::string> kondisiPlan = {
        "TIDAK_LAYAK_DARURAT", "SEDERHANA_SEMI_PERMANEN", "PERMANEN_LAYAK",
        "SEDERHANA_SEMI_PERMANEN", "TIDAK_LAYAK_DARURAT", "PERMANEN_LAYAK",
        "SEDERHANA_SEMI_PERMANEN", "TIDAK_LAYAK_DARURAT", "PERMANEN_LAYAK",
        "SEDERHANA_SEMI_PERMANEN"};
    const std::vector<std::string> asetPlan = {
        "TIDAK_ADA", "TERBATAS", "MEMADAI", "TERBATAS", "TIDAK_ADA", "MEMADAI",
        "TERBATAS", "TIDAK_ADA", "MEMADAI", "TERBATAS"};
    const std::vector<std::string> bantuanPlan = {
        "MENERIMA", "TIDAK_MENERIMA", "MENERIMA", "TIDAK_MENERIMA", "MENERIMA",
        "TIDAK_MENERIMA", "MENERIMA", "TIDAK_MENERIMA", "MENERIMA", "TIDAK_MENERIMA"};
    const std::vector<double> ipkPlan = {4.00, 3.75, 3.50, 3.25, 3.00,
                                         2.75, 2.50, 2.25, 2.00, 0.00};
    const std::vector<std::string> prestasiPlan = {
        "NASIONAL_INTERNASIONAL", "PROVINSI", "UNIVERSITAS_KABUPATEN", "INSTITUSI_PRODI",
        "TIDAK_ADA", "NASIONAL_INTERNASIONAL", "PROVINSI", "UNIVERSITAS_KABUPATEN",
        "INSTITUSI_PRODI", "TIDAK_ADA"};
    const std::vector<std::string> kontribusiPlan = {
        "TINGGI", "SEDANG", "RENDAH", "TINGGI", "SEDANG",
        "RENDAH", "TINGGI", "SEDANG", "RENDAH", "TINGGI"};
    const std::vector<std::string> generasiPlan = {
        "YA", "TIDAK", "YA", "TIDAK", "YA", "TIDAK", "YA", "TIDAK", "YA", "TIDAK"};
    const std::vector<std::string> belumPlan = {
        "BELUM_PERNAH", "PERNAH", "BELUM_PERNAH", "PERNAH", "BELUM_PERNAH",
        "PERNAH", "BELUM_PERNAH", "PERNAH", "BELUM_PERNAH", "PERNAH"};

    std::vector<Record> records;
    records.reserve(30);

    for (int i = 0; i < 30; ++i) {
        if (i == 11) {
            Record copy = records[10];
            copy.id = 12;
            copy.nama = paddedId(12);
            copy.wilayah = wilayah[11];
            records.push_back(copy);
            continue;
        }

        Record record;
        record.id = i + 1;
        record.nama = paddedId(record.id);
        record.wilayah = wilayah[static_cast<std::size_t>(i)];

        if (i < 10) {
            record.pendapatan = incomeBoundary[static_cast<std::size_t>(i)];
            record.tanggungan = tanggunganPlan[static_cast<std::size_t>(i)];
            record.kondisi_rumah = kondisiPlan[static_cast<std::size_t>(i)];
            record.aset = asetPlan[static_cast<std::size_t>(i)];
            record.bantuan = bantuanPlan[static_cast<std::size_t>(i)];
            record.ipk = ipkPlan[static_cast<std::size_t>(i)];
            record.prestasi = prestasiPlan[static_cast<std::size_t>(i)];
            record.kontribusi = kontribusiPlan[static_cast<std::size_t>(i)];
            record.generasi = generasiPlan[static_cast<std::size_t>(i)];
            record.belum = belumPlan[static_cast<std::size_t>(i)];
        } else {
            record.pendapatan = randomIncome(rng, record.wilayah);
            const int tier = incomeTier(record.pendapatan);
            record.tanggungan = pickTanggungan(rng, tier);
            record.kondisi_rumah = pickKondisi(rng, tier);
            record.aset = pickAset(rng, tier);
            record.bantuan = pickBantuan(rng, tier);
            record.ipk = randomIpk(rng);
            record.prestasi = pickPrestasi(rng, record.ipk);
            record.kontribusi = pickKontribusi(rng, record.prestasi);
            record.generasi = pickGenerasi(rng, tier);
            record.belum = pickBelum(rng, record.generasi);
        }

        record.data_origin = "SYNTHETIC";
        record.seed = seed;
        records.push_back(record);
    }

    std::string error;
    if (!validateRecords(records, seed, error)) {
        std::cerr << "Validation failed: " << error << "\n";
        return 1;
    }

    if (!writeCsv(records, outputPath)) {
        std::cerr << "Gagal menulis file output\n";
        return 1;
    }

    printSummary(records, outputPath, seed);
    return 0;
}

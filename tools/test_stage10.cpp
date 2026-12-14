#include "csv_loader.h"
#include "linked_list.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

struct TestState {
    int passed = 0;
    int failed = 0;
};

void check(TestState& state, bool condition, const std::string& name) {
    if (condition) {
        ++state.passed;
        std::cout << "[PASS] " << name << '\n';
    } else {
        ++state.failed;
        std::cout << "[FAIL] " << name << '\n';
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

bool incomeBandPresent(const LinkedList& list, long long low, long long high, bool upperOpen) {
    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const long long value = node->data.pendapatan_per_kapita;
        if (value >= low && (upperOpen ? value <= high : value < high)) {
            return true;
        }
    }
    return false;
}

bool indicatorEqual(const Candidate& a, const Candidate& b) {
    return a.wilayah == b.wilayah &&
           a.pendapatan_per_kapita == b.pendapatan_per_kapita &&
           a.tanggungan == b.tanggungan &&
           a.kondisi_rumah == b.kondisi_rumah &&
           a.aset == b.aset &&
           a.bantuan_sosial == b.bantuan_sosial &&
           std::fabs(a.ipk - b.ipk) < 1e-9 &&
           a.prestasi == b.prestasi &&
           a.kontribusi == b.kontribusi &&
           a.generasi_pertama == b.generasi_pertama &&
           a.belum_pernah_beasiswa == b.belum_pernah_beasiswa &&
           a.data_origin == b.data_origin &&
           a.seed == b.seed;
}

void testDatasetStructure(TestState& state) {
    LinkedList list;
    LoadResult result;
    const bool loaded = loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result);
    check(state, loaded && result.success, "dataset: load berhasil");
    check(state, result.recordsLoaded == 30 && list.count() == 30, "dataset: tepat 30 record");

    const std::vector<std::string> kondisiRumah = {
        "PERMANEN_LAYAK", "SEDERHANA_SEMI_PERMANEN", "TIDAK_LAYAK_DARURAT"};
    const std::vector<std::string> aset = {"MEMADAI", "TERBATAS", "TIDAK_ADA"};
    const std::vector<std::string> bantuan = {"MENERIMA", "TIDAK_MENERIMA"};
    const std::vector<std::string> prestasi = {
        "TIDAK_ADA", "INSTITUSI_PRODI", "UNIVERSITAS_KABUPATEN", "PROVINSI",
        "NASIONAL_INTERNASIONAL"};
    const std::vector<std::string> kontribusi = {"RENDAH", "SEDANG", "TINGGI"};
    const std::vector<std::string> booleanValues = {"YA", "TIDAK"};
    const std::vector<std::string> belumPernahValues = {"BELUM_PERNAH", "PERNAH"};

    std::vector<int> idSeen(31, 0);
    std::vector<int> regionCount(6, 0);
    std::vector<int> tanggunganSeen(8, 0);
    std::vector<int> kondisiSeen(3, 0);
    std::vector<int> asetSeen(3, 0);
    std::vector<int> bantuanSeen(2, 0);
    std::vector<int> prestasiSeen(5, 0);
    std::vector<int> kontribusiSeen(3, 0);
    std::vector<int> generasiSeen(2, 0);
    std::vector<int> belumSeen(2, 0);
    bool idsValid = true;
    bool namesValid = true;
    bool regionsValid = true;
    bool incomeValid = true;
    bool ipkValid = true;
    bool categoriesValid = true;
    bool metadataValid = true;
    bool statusValid = true;
    bool ipkBoundary = false;

    for (const Node* node = list.head(); node != nullptr; node = node->next) {
        const Candidate& c = node->data;
        if (c.id < 1 || c.id > 30 || idSeen[static_cast<std::size_t>(c.id)] != 0) {
            idsValid = false;
        } else {
            idSeen[static_cast<std::size_t>(c.id)] = 1;
        }

        std::string expectedName = "Calon-";
        expectedName += (c.id < 10 ? "0" : "");
        expectedName += std::to_string(c.id);
        if (c.nama != expectedName) {
            namesValid = false;
        }

        if (c.wilayah.size() == 9 && c.wilayah.rfind("REGION_0", 0) == 0) {
            const int regionIndex = c.wilayah[8] - '1';
            if (regionIndex >= 0 && regionIndex < 6) {
                ++regionCount[static_cast<std::size_t>(regionIndex)];
            } else {
                regionsValid = false;
            }
        } else {
            regionsValid = false;
        }

        if (c.pendapatan_per_kapita < 0) {
            incomeValid = false;
        }
        if (!std::isfinite(c.ipk) || c.ipk < 0.0 || c.ipk > 4.0) {
            ipkValid = false;
        }
        if (std::fabs(c.ipk) < 1e-9 || std::fabs(c.ipk - 4.0) < 1e-9) {
            ipkBoundary = true;
        }
        if (c.tanggungan >= 0 && c.tanggungan <= 7) {
            ++tanggunganSeen[static_cast<std::size_t>(c.tanggungan)];
        } else {
            categoriesValid = false;
        }

        if (!categoryAllowed(c.kondisi_rumah, kondisiRumah) ||
            !categoryAllowed(c.aset, aset) || !categoryAllowed(c.bantuan_sosial, bantuan) ||
            !categoryAllowed(c.prestasi, prestasi) || !categoryAllowed(c.kontribusi, kontribusi) ||
            !categoryAllowed(c.generasi_pertama, booleanValues) ||
            !categoryAllowed(c.belum_pernah_beasiswa, belumPernahValues)) {
            categoriesValid = false;
        } else {
            for (std::size_t i = 0; i < kondisiRumah.size(); ++i) {
                if (c.kondisi_rumah == kondisiRumah[i]) {
                    ++kondisiSeen[i];
                }
            }
            for (std::size_t i = 0; i < aset.size(); ++i) {
                if (c.aset == aset[i]) {
                    ++asetSeen[i];
                }
            }
            for (std::size_t i = 0; i < bantuan.size(); ++i) {
                if (c.bantuan_sosial == bantuan[i]) {
                    ++bantuanSeen[i];
                }
            }
            for (std::size_t i = 0; i < prestasi.size(); ++i) {
                if (c.prestasi == prestasi[i]) {
                    ++prestasiSeen[i];
                }
            }
            for (std::size_t i = 0; i < kontribusi.size(); ++i) {
                if (c.kontribusi == kontribusi[i]) {
                    ++kontribusiSeen[i];
                }
            }
            for (std::size_t i = 0; i < booleanValues.size(); ++i) {
                if (c.generasi_pertama == booleanValues[i]) {
                    ++generasiSeen[i];
                }
            }
            for (std::size_t i = 0; i < belumPernahValues.size(); ++i) {
                if (c.belum_pernah_beasiswa == belumPernahValues[i]) {
                    ++belumSeen[i];
                }
            }
        }

        if (c.data_origin != "SYNTHETIC" || c.seed != 42) {
            metadataValid = false;
        }
        if (c.status != Status::VALID) {
            statusValid = false;
        }
    }

    bool allIdsPresent = true;
    for (int id = 1; id <= 30; ++id) {
        if (idSeen[static_cast<std::size_t>(id)] == 0) {
            allIdsPresent = false;
        }
    }

    check(state, idsValid && allIdsPresent, "dataset: ID 1..30 unik dan lengkap");
    check(state, namesValid, "dataset: nama Calon-01..Calon-30");
    check(state, regionsValid, "dataset: wilayah REGION_01..REGION_06 sah");
    check(state, regionCount == std::vector<int>({9, 7, 5, 4, 3, 2}),
          "dataset: frekuensi wilayah 9/7/5/4/3/2");
    check(state, incomeValid, "dataset: pendapatan non-negatif");
    check(state, ipkValid && ipkBoundary, "dataset: IPK 0..4 dengan batas 0.00 dan 4.00");
    check(state, categoriesValid, "dataset: semua kategori dikenal");
    check(state, metadataValid, "dataset: data_origin SYNTHETIC dan seed 42");
    check(state, statusValid, "dataset: semua record dimuat sebagai VALID");

    bool tanggunganRange = true;
    for (int value = 0; value <= 7; ++value) {
        if (tanggunganSeen[static_cast<std::size_t>(value)] == 0) {
            tanggunganRange = false;
        }
    }
    check(state, tanggunganRange, "dataset: tanggungan mencakup 0..7");

    bool kategoriLengkap = true;
    for (int value : kondisiSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : asetSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : bantuanSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : prestasiSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : kontribusiSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : generasiSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    for (int value : belumSeen) {
        kategoriLengkap = kategoriLengkap && value > 0;
    }
    check(state, kategoriLengkap, "dataset: seluruh kategori terwakili");
}

void testBoundaryCoverage(TestState& state) {
    LinkedList list;
    LoadResult result;
    loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result);

    const long long expectedBoundary[10] = {
        500000, 500001, 1000000, 1000001, 1500000,
        1500001, 2500000, 2500001, 4000000, 4000001};
    bool boundaryValid = true;
    for (int id = 1; id <= 10; ++id) {
        const Node* node = list.findById(id);
        if (node == nullptr ||
            node->data.pendapatan_per_kapita != expectedBoundary[id - 1]) {
            boundaryValid = false;
        }
    }
    check(state, boundaryValid, "batas: ID 1..10 memakai nilai batas pita pendapatan");

    check(state, incomeBandPresent(list, 0, 500000, true), "pita: <=500.000 terwakili");
    check(state, incomeBandPresent(list, 500001, 1000000, true), "pita: 500.001-1.000.000 terwakili");
    check(state, incomeBandPresent(list, 1000001, 1500000, true), "pita: 1.000.001-1.500.000 terwakili");
    check(state, incomeBandPresent(list, 1500001, 2500000, true), "pita: 1.500.001-2.500.000 terwakili");
    check(state, incomeBandPresent(list, 2500001, 4000000, true), "pita: 2.500.001-4.000.000 terwakili");
    check(state, incomeBandPresent(list, 4000001, std::numeric_limits<long long>::max(), true),
          "pita: >4.000.000 terwakili");
}

void testTieRelation(TestState& state) {
    LinkedList list;
    LoadResult result;
    loadCandidatesFromCsv("data/dataset_synthetic.csv", list, result);

    const Node* eleven = list.findById(11);
    const Node* twelve = list.findById(12);
    check(state, eleven != nullptr && twelve != nullptr, "tie: ID 11 dan 12 ada");
    check(state, eleven != nullptr && twelve != nullptr && indicatorEqual(eleven->data, twelve->data),
          "tie: indikator ID 11 dan 12 identik");
    check(state, eleven != nullptr && twelve != nullptr && eleven->data.id != twelve->data.id,
          "tie: ID 11 dan 12 berbeda identitas");
}

}  // namespace

int main() {
    TestState state;
    testDatasetStructure(state);
    testBoundaryCoverage(state);
    testTieRelation(state);
    std::cout << "\nRingkasan: " << state.passed << " PASS, " << state.failed << " FAIL\n";
    return state.failed == 0 ? 0 : 1;
}

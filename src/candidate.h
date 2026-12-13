#pragma once

#include <string>

enum class Status {
    VALID,
    DATA_INCOMPLETE,
    INVALID
};

inline const char* statusToString(Status status) {
    switch (status) {
        case Status::VALID:
            return "VALID";
        case Status::DATA_INCOMPLETE:
            return "DATA_INCOMPLETE";
        case Status::INVALID:
            return "INVALID";
    }
    return "INVALID";
}

struct Candidate {
    int id = 0;
    std::string nama;
    std::string wilayah;
    long long pendapatan_per_kapita = 0;
    int tanggungan = 0;
    std::string kondisi_rumah;
    std::string aset;
    std::string bantuan_sosial;
    double ipk = 0.0;
    std::string prestasi;
    std::string kontribusi;
    std::string generasi_pertama;
    std::string belum_pernah_beasiswa;
    std::string data_origin = "SYNTHETIC";
    int seed = 42;

    double skor_pendapatan = 0.0;
    double skor_tanggungan = 0.0;
    double skor_rumah = 0.0;
    double skor_aset = 0.0;
    double skor_bantuan = 0.0;
    double skor_ipk = 0.0;
    double skor_prestasi = 0.0;
    double skor_kontribusi = 0.0;
    double skor_wilayah = 0.0;
    double skor_generasi = 0.0;
    double skor_belum_pernah = 0.0;
    double skor_E = 0.0;
    double skor_P = 0.0;
    double skor_R = 0.0;
    double skor_akhir = 0.0;
    int frekuensi_wilayah = 0;

    Status status = Status::VALID;
    std::string alasan_status;
};

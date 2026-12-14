
const WB_WEIGHTS = Object.freeze({
  E: Object.freeze({ pendapatan: 0.4, tanggungan: 0.15, rumah: 0.2, aset: 0.15, bantuan: 0.1 }),
  P: Object.freeze({ ipk: 0.4, prestasi: 0.4, kontribusi: 0.2 }),
  R: Object.freeze({ wilayah: 0.4, generasi: 0.3, belum: 0.3 }),
  final: Object.freeze({ E: 0.5, P: 0.3, R: 0.2 }),
  epsilon: 1e-9
});

const WB_ALLOWED = Object.freeze({
  rumah: ["PERMANEN_LAYAK", "SEDERHANA_SEMI_PERMANEN", "TIDAK_LAYAK_DARURAT"],
  aset: ["MEMADAI", "TERBATAS", "TIDAK_ADA"],
  bantuan: ["MENERIMA", "TIDAK_MENERIMA", "TIDAK_DIKETAHUI"],
  prestasi: ["TIDAK_ADA", "INSTITUSI_PRODI", "UNIVERSITAS_KABUPATEN", "PROVINSI", "NASIONAL_INTERNASIONAL"],
  kontribusi: ["RENDAH", "SEDANG", "TINGGI"],
  generasi: ["YA", "TIDAK", "TIDAK_DIKETAHUI"],
  belum: ["BELUM_PERNAH", "PERNAH", "TIDAK_DIKETAHUI"]
});

function wbNearlyEqual(a, b) {
  return Math.abs(a - b) <= WB_WEIGHTS.epsilon;
}

function wbInRange(value, low, high) {
  return Number.isFinite(value) && value >= low - WB_WEIGHTS.epsilon && value <= high + WB_WEIGHTS.epsilon;
}

function wbParseCsvLine(line) {
  const fields = [];
  let current = "";
  let quoted = false;
  for (let i = 0; i < line.length; ++i) {
    const ch = line[i];
    if (quoted) {
      if (ch === '"') {
        if (i + 1 < line.length && line[i + 1] === '"') {
          current += '"';
          ++i;
        } else {
          quoted = false;
        }
      } else {
        current += ch;
      }
    } else if (ch === ',') {
      fields.push(current.trim());
      current = "";
    } else if (ch === '"') {
      if (current.length > 0) {
        throw new Error("Kutip tidak valid");
      }
      quoted = true;
    } else {
      current += ch;
    }
  }
  if (quoted) {
    throw new Error("Kutip tidak ditutup");
  }
  fields.push(current.trim());
  return fields;
}

function wbParseInteger(text) {
  if (text === "" || !/^[+-]?\d+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  return Number.isSafeInteger(value) ? value : null;
}

function wbParseNumber(text) {
  if (text === "") {
    return null;
  }
  const value = Number(text);
  return Number.isFinite(value) ? value : null;
}

function wbParseDataset(csvText) {
  const lines = csvText.split(/\r?\n/);
  const expectedHeader = "id,nama,wilayah,pendapatan_per_kapita,tanggungan,kondisi_rumah,aset,bantuan_sosial,ipk,prestasi,kontribusi,generasi_pertama,belum_pernah_beasiswa,data_origin,seed";
  if (lines[0] !== expectedHeader) {
    throw new Error("Header CSV tidak sesuai");
  }
  const records = [];
  const seen = new Set();
  for (let i = 1; i < lines.length; ++i) {
    const line = lines[i];
    if (line.trim() === "") {
      continue;
    }
    const f = wbParseCsvLine(line);
    if (f.length !== 15) {
      throw new Error(`Baris ${i + 1}: jumlah field tidak sesuai`);
    }
    const id = wbParseInteger(f[0]);
    const income = wbParseInteger(f[3]);
    const tanggungan = wbParseInteger(f[4]);
    const ipk = wbParseNumber(f[8]);
    const seed = wbParseInteger(f[14]);
    if (id === null || id <= 0 || income === null || income < 0 ||
        tanggungan === null || tanggungan < 0 || ipk === null || ipk < 0 || ipk > 4 ||
        seed === null || seed < 0 || f[1] === "" || f[2] === "") {
      throw new Error(`Baris ${i + 1}: nilai tidak sah`);
    }
    if (seen.has(id)) {
      throw new Error(`Baris ${i + 1}: ID duplikat`);
    }
    seen.add(id);
    records.push({
      id,
      nama: f[1],
      wilayah: f[2],
      pendapatan_per_kapita: income,
      tanggungan,
      kondisi_rumah: f[5],
      aset: f[6],
      bantuan_sosial: f[7],
      ipk,
      prestasi: f[9],
      kontribusi: f[10],
      generasi_pertama: f[11],
      belum_pernah_beasiswa: f[12],
      data_origin: f[13],
      seed
    });
  }
  return records;
}

function wbClassify(record) {
  const invalid = [];
  const incomplete = [];
  if (!(Number.isSafeInteger(record.id) && record.id > 0)) {
    invalid.push("ID tidak sah");
  }
  if (record.nama === "") incomplete.push("Nama kosong");
  if (record.wilayah === "") incomplete.push("Wilayah kosong");
  if (!Number.isFinite(record.pendapatan_per_kapita) || record.pendapatan_per_kapita < 0) {
    invalid.push("Pendapatan negatif");
  }
  if (!Number.isSafeInteger(record.tanggungan) || record.tanggungan < 0) {
    invalid.push("Tanggungan negatif");
  }
  if (record.kondisi_rumah === "") {
    incomplete.push("Kondisi rumah kosong");
  } else if (!WB_ALLOWED.rumah.includes(record.kondisi_rumah)) {
    invalid.push("Kategori kondisi rumah tidak dikenal");
  }
  if (record.aset === "") {
    incomplete.push("Aset kosong");
  } else if (!WB_ALLOWED.aset.includes(record.aset)) {
    invalid.push("Kategori aset tidak dikenal");
  }
  if (record.bantuan_sosial === "" || record.bantuan_sosial === "TIDAK_DIKETAHUI") {
    incomplete.push(record.bantuan_sosial === "" ? "Bantuan sosial kosong" : "Bantuan sosial tidak diketahui");
  } else if (!WB_ALLOWED.bantuan.includes(record.bantuan_sosial)) {
    invalid.push("Kategori bantuan tidak dikenal");
  }
  if (!Number.isFinite(record.ipk) || record.ipk < 0 || record.ipk > 4) {
    invalid.push("IPK di luar 0..4");
  }
  if (record.prestasi === "") {
    incomplete.push("Prestasi kosong");
  } else if (!WB_ALLOWED.prestasi.includes(record.prestasi)) {
    invalid.push("Kategori prestasi tidak dikenal");
  }
  if (record.kontribusi === "") {
    incomplete.push("Kontribusi kosong");
  } else if (!WB_ALLOWED.kontribusi.includes(record.kontribusi)) {
    invalid.push("Kategori kontribusi tidak dikenal");
  }
  if (record.generasi_pertama === "" || record.generasi_pertama === "TIDAK_DIKETAHUI") {
    incomplete.push(record.generasi_pertama === "" ? "Generasi pertama kosong" : "Generasi pertama tidak diketahui");
  } else if (!WB_ALLOWED.generasi.includes(record.generasi_pertama)) {
    invalid.push("Nilai generasi pertama tidak dikenal");
  }
  if (record.belum_pernah_beasiswa === "" || record.belum_pernah_beasiswa === "TIDAK_DIKETAHUI") {
    incomplete.push(record.belum_pernah_beasiswa === "" ? "Status beasiswa kosong" : "Status beasiswa tidak diketahui");
  } else if (!WB_ALLOWED.belum.includes(record.belum_pernah_beasiswa)) {
    invalid.push("Nilai status beasiswa tidak dikenal");
  }
  if (record.data_origin === "") {
    incomplete.push("Asal data kosong");
  } else if (record.data_origin !== "SYNTHETIC") {
    invalid.push("Data bukan SYNTHETIC");
  }
  if (invalid.length > 0) {
    return { status: "INVALID", reason: invalid.join("; ") };
  }
  if (incomplete.length > 0) {
    return { status: "DATA_INCOMPLETE", reason: incomplete.join("; ") };
  }
  return { status: "VALID", reason: "" };
}

function wbScorePendapatan(value) {
  if (value <= 500000) return 100;
  if (value <= 1000000) return 80;
  if (value <= 1500000) return 60;
  if (value <= 2500000) return 40;
  if (value <= 4000000) return 20;
  return 0;
}

function wbScoreTanggungan(value) {
  if (value <= 1) return 20;
  if (value <= 3) return 40;
  if (value <= 5) return 70;
  return 100;
}

function wbScoreRumah(value) {
  if (value === "PERMANEN_LAYAK") return 20;
  if (value === "SEDERHANA_SEMI_PERMANEN") return 60;
  return 100;
}

function wbScoreAset(value) {
  if (value === "MEMADAI") return 0;
  if (value === "TERBATAS") return 50;
  return 100;
}

function wbScoreBantuan(value) {
  if (value === "MENERIMA") return 100;
  return 0;
}

function wbScorePrestasi(value) {
  const table = { TIDAK_ADA: 0, INSTITUSI_PRODI: 25, UNIVERSITAS_KABUPATEN: 50, PROVINSI: 75, NASIONAL_INTERNASIONAL: 100 };
  return table[value];
}

function wbScoreKontribusi(value) {
  const table = { RENDAH: 0, SEDANG: 50, TINGGI: 100 };
  return table[value];
}

function wbWilayahScoreForLevel(totalLevels, levelIndex) {
  if (totalLevels <= 0 || levelIndex < 0 || levelIndex >= totalLevels) return NaN;
  if (totalLevels === 1) return 50;
  if (totalLevels === 2) return levelIndex === 0 ? 100 : 0;
  const lowCount = Math.floor(totalLevels / 3);
  const highCount = lowCount;
  if (levelIndex < lowCount) return 100;
  if (levelIndex >= totalLevels - highCount) return 0;
  return 50;
}

function wbBuildWilayahTable(records) {
  const regions = [];
  const counts = [];
  for (const record of records) {
    if (record.wilayah !== "") {
      let found = false;
      for (let i = 0; i < regions.length; ++i) {
        if (regions[i] === record.wilayah) {
          counts[i] += 1;
          found = true;
          break;
        }
      }
      if (!found) {
        regions.push(record.wilayah);
        counts.push(1);
      }
    }
  }
  const levels = [];
  for (const count of counts) {
    if (!levels.includes(count)) levels.push(count);
  }
  levels.sort((a, b) => a - b);
  const scores = levels.map((level, index) => wbWilayahScoreForLevel(levels.length, index));
  const table = {};
  for (let i = 0; i < regions.length; ++i) {
    const levelIndex = levels.indexOf(counts[i]);
    table[regions[i]] = { frequency: counts[i], score: scores[levelIndex] };
  }
  return table;
}

function wbComputeScores(records) {
  const wilayahTable = wbBuildWilayahTable(records);
  const summary = { total: records.length, valid: 0, incomplete: 0, invalid: 0 };
  const scored = records.map((source) => {
    const record = Object.assign({}, source);
    const classified = wbClassify(record);
    record.status = classified.status;
    record.alasan_status = classified.reason;
    if (classified.status !== "VALID") {
      record.E = NaN;
      record.P = NaN;
      record.R = NaN;
      record.S = NaN;
      record.indicators = {};
      if (classified.status === "DATA_INCOMPLETE") summary.incomplete += 1;
      else summary.invalid += 1;
      return record;
    }
    const indicators = {
      pendapatan: wbScorePendapatan(record.pendapatan_per_kapita),
      tanggungan: wbScoreTanggungan(record.tanggungan),
      rumah: wbScoreRumah(record.kondisi_rumah),
      aset: wbScoreAset(record.aset),
      bantuan: wbScoreBantuan(record.bantuan_sosial),
      ipk: (record.ipk / 4) * 100,
      prestasi: wbScorePrestasi(record.prestasi),
      kontribusi: wbScoreKontribusi(record.kontribusi),
      wilayah: wilayahTable[record.wilayah].score,
      generasi: record.generasi_pertama === "YA" ? 100 : 0,
      belum: record.belum_pernah_beasiswa === "BELUM_PERNAH" ? 100 : 0
    };
    const w = WB_WEIGHTS;
    record.E = w.E.pendapatan * indicators.pendapatan + w.E.tanggungan * indicators.tanggungan +
      w.E.rumah * indicators.rumah + w.E.aset * indicators.aset + w.E.bantuan * indicators.bantuan;
    record.P = w.P.ipk * indicators.ipk + w.P.prestasi * indicators.prestasi +
      w.P.kontribusi * indicators.kontribusi;
    record.R = w.R.wilayah * indicators.wilayah + w.R.generasi * indicators.generasi +
      w.R.belum * indicators.belum;
    record.S = w.final.E * record.E + w.final.P * record.P + w.final.R * record.R;
    record.indicators = indicators;
    record.frekuensi_wilayah = wilayahTable[record.wilayah].frequency;
    summary.valid += 1;
    return record;
  });
  return { records: scored, summary, wilayahTable };
}

function wbMorePriority(left, right) {
  if (Math.abs(left.S - right.S) > WB_WEIGHTS.epsilon) return left.S > right.S;
  if (Math.abs(left.E - right.E) > WB_WEIGHTS.epsilon) return left.E > right.E;
  return left.id < right.id;
}

function wbSelectionSort(records) {
  const result = records.slice();
  for (let i = 0; i < result.length - 1; ++i) {
    let selected = i;
    for (let j = i + 1; j < result.length; ++j) {
      if (wbMorePriority(result[j], result[selected])) selected = j;
    }
    if (selected !== i) {
      const temp = result[i];
      result[i] = result[selected];
      result[selected] = temp;
    }
  }
  return result;
}

function wbBuildRanking(scored) {
  return wbSelectionSort(scored.records.filter((record) => record.status === "VALID"));
}

function wbLinearSearch(records, field, query) {
  const result = [];
  for (const record of records) {
    if (String(record[field]) === String(query)) result.push(record);
  }
  return result;
}

function wbFormatScore(value) {
  return Number.isFinite(value) ? value.toFixed(2) : "-";
}

function wbQuantile(values, fraction) {
  const sorted = values.slice().sort((a, b) => a - b);
  if (sorted.length === 0) return NaN;
  if (sorted.length === 1) return sorted[0];
  const position = fraction * (sorted.length - 1);
  const lower = Math.floor(position);
  const upper = Math.min(lower + 1, sorted.length - 1);
  const weight = position - lower;
  return sorted[lower] * (1 - weight) + sorted[upper] * weight;
}

function wbStats(values) {
  const sorted = values.slice().sort((a, b) => a - b);
  const mean = sorted.reduce((total, value) => total + value, 0) / sorted.length;
  const q1 = wbQuantile(sorted, 0.25);
  const q3 = wbQuantile(sorted, 0.75);
  const iqr = q3 - q1;
  const lowFence = q1 - 1.5 * iqr;
  const highFence = q3 + 1.5 * iqr;
  return {
    min: sorted[0],
    max: sorted[sorted.length - 1],
    mean,
    median: wbQuantile(sorted, 0.5),
    q1,
    q3,
    outlierLow: sorted.filter((value) => value < lowFence).length,
    outlierHigh: sorted.filter((value) => value > highFence).length
  };
}

const WB_ENGINE = Object.freeze({
  parseDataset: wbParseDataset,
  classify: wbClassify,
  computeScores: wbComputeScores,
  buildRanking: wbBuildRanking,
  linearSearch: wbLinearSearch,
  selectionSort: wbSelectionSort,
  wilayahScoreForLevel: wbWilayahScoreForLevel,
  formatScore: wbFormatScore,
  stats: wbStats,
  weights: WB_WEIGHTS
});

if (typeof module !== "undefined" && module.exports) {
  module.exports = WB_ENGINE;
}

if (typeof document !== "undefined") {
(function () {
  const parsed = wbParseDataset(WB_RAW_CSV);
  let records = wbComputeScores(parsed).records;
  let ranking = wbBuildRanking({ records });

  const tableBody = document.getElementById("record-table-body");
  const rankingBody = document.getElementById("ranking-table-body");
  const excludedBody = document.getElementById("excluded-table-body");
  const statusSummary = document.getElementById("status-summary");
  const statSummary = document.getElementById("stat-summary");
  const message = document.getElementById("message");
  const searchInput = document.getElementById("search-value");
  const searchMode = document.getElementById("search-mode");
  const sampleForm = document.getElementById("sample-form");

  function showMessage(text) {
    message.textContent = text;
  }

  function render() {
    const computed = wbComputeScores(records.map((record) => {
      const copy = Object.assign({}, record);
      delete copy.status;
      delete copy.alasan_status;
      delete copy.E;
      delete copy.P;
      delete copy.R;
      delete copy.S;
      delete copy.indicators;
      delete copy.frekuensi_wilayah;
      return copy;
    }));
    records = computed.records;
    ranking = wbBuildRanking(computed);

    tableBody.innerHTML = "";
    for (const record of records) {
      const row = document.createElement("tr");
      row.dataset.id = String(record.id);
      row.innerHTML = `<td>${record.id}</td><td>${record.nama}</td><td>${record.wilayah}</td>` +
        `<td>${record.pendapatan_per_kapita}</td><td>${record.tanggungan}</td><td>${record.ipk.toFixed(2)}</td>` +
        `<td><span class="status status-${record.status}">${record.status}</span></td>` +
        `<td>${wbFormatScore(record.E)}</td><td>${wbFormatScore(record.P)}</td>` +
        `<td>${wbFormatScore(record.R)}</td><td>${wbFormatScore(record.S)}</td>`;
      tableBody.appendChild(row);
    }

    rankingBody.innerHTML = "";
    ranking.forEach((record, index) => {
      const row = document.createElement("tr");
      row.innerHTML = `<td>${index + 1}</td><td>${record.id}</td><td>${record.nama}</td>` +
        `<td>${record.wilayah}</td><td>${wbFormatScore(record.E)}</td>` +
        `<td>${wbFormatScore(record.P)}</td><td>${wbFormatScore(record.R)}</td>` +
        `<td>${wbFormatScore(record.S)}</td>`;
      rankingBody.appendChild(row);
    });

    excludedBody.innerHTML = "";
    const excluded = records.filter((record) => record.status !== "VALID");
    if (excluded.length === 0) {
      const row = document.createElement("tr");
      row.innerHTML = '<td colspan="4">Tidak ada record DATA_INCOMPLETE/INVALID.</td>';
      excludedBody.appendChild(row);
    } else {
      for (const record of excluded) {
        const row = document.createElement("tr");
        row.innerHTML = `<td>${record.id}</td><td>${record.nama}</td><td>${record.status}</td>` +
          `<td>${record.alasan_status}</td>`;
        excludedBody.appendChild(row);
      }
    }

    const s = computed.summary;
    statusSummary.textContent = `total=${s.total} | VALID=${s.valid} | DATA_INCOMPLETE=${s.incomplete} | INVALID=${s.invalid}`;
    const sStats = wbStats(ranking.map((record) => record.S));
    const eStats = wbStats(ranking.map((record) => record.E));
    statSummary.textContent = `S min=${sStats.min.toFixed(2)} max=${sStats.max.toFixed(2)} mean=${sStats.mean.toFixed(2)} median=${sStats.median.toFixed(2)} | E mean=${eStats.mean.toFixed(2)}`;
  }

  document.getElementById("btn-compute").addEventListener("click", () => {
    render();
    showMessage("Skor E/P/R/S dihitung ulang dari dataset aktif.");
  });

  document.getElementById("btn-rank").addEventListener("click", () => {
    render();
    showMessage(`Ranking menampilkan ${ranking.length} record VALID.`);
  });

  document.getElementById("btn-search").addEventListener("click", () => {
    render();
    const query = searchInput.value.trim();
    if (query === "") {
      showMessage("Masukkan nilai pencarian.");
      return;
    }
    const field = searchMode.value === "wilayah" ? "wilayah" : "id";
    const found = wbLinearSearch(records, field, field === "id" ? Number(query) : query);
    const foundIds = new Set(found.map((record) => String(record.id)));
    Array.from(tableBody.querySelectorAll("tr")).forEach((row) => {
      if (!foundIds.has(row.dataset.id)) {
        row.remove();
      }
    });
    tableBody.innerHTML = "";
    for (const record of found) {
      const row = document.createElement("tr");
      row.dataset.id = String(record.id);
      row.innerHTML = `<td>${record.id}</td><td>${record.nama}</td><td>${record.wilayah}</td>` +
        `<td>${record.pendapatan_per_kapita}</td><td>${record.tanggungan}</td><td>${record.ipk.toFixed(2)}</td>` +
        `<td><span class="status status-${record.status}">${record.status}</span></td>` +
        `<td>${wbFormatScore(record.E)}</td><td>${wbFormatScore(record.P)}</td>` +
        `<td>${wbFormatScore(record.R)}</td><td>${wbFormatScore(record.S)}</td>`;
      tableBody.appendChild(row);
    }
    showMessage(`Pencarian ${field}="${query}": ${found.length} record.`);
  });

  sampleForm.addEventListener("submit", (event) => {
    event.preventDefault();
    const data = new FormData(sampleForm);
    const candidate = {
      id: records.length + 1,
      nama: String(data.get("nama") || "").trim(),
      wilayah: String(data.get("wilayah") || "").trim(),
      pendapatan_per_kapita: wbParseInteger(String(data.get("pendapatan"))),
      tanggungan: wbParseInteger(String(data.get("tanggungan"))),
      kondisi_rumah: String(data.get("rumah")),
      aset: String(data.get("aset")),
      bantuan_sosial: String(data.get("bantuan")),
      ipk: wbParseNumber(String(data.get("ipk"))),
      prestasi: String(data.get("prestasi")),
      kontribusi: String(data.get("kontribusi")),
      generasi_pertama: String(data.get("generasi")),
      belum_pernah_beasiswa: String(data.get("belum")),
      data_origin: "SYNTHETIC",
      seed: 42
    };
    if (candidate.pendapatan_per_kapita === null || candidate.tanggungan === null || candidate.ipk === null) {
      showMessage("Gagal: pendapatan, tanggungan, dan IPK harus berupa angka.");
      return;
    }
    records.push(candidate);
    render();
    showMessage(`Record contoh ditambahkan sebagai ID ${candidate.id} dan statusnya ${records[records.length - 1].status}.`);
  });

  document.getElementById("btn-reset").addEventListener("click", () => {
    records = wbComputeScores(wbParseDataset(WB_RAW_CSV)).records;
    render();
    showMessage("Dataset dikembalikan ke 30 record sintetis seed 42.");
  });

  render();
})();
}

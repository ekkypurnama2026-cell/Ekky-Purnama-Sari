const assert = require("assert");
const fs = require("fs");
const path = require("path");
const root = path.resolve(__dirname, "..");
const engine = require(path.join(root, "web", "app.js"));
const dataset = require(path.join(root, "web", "dataset.js"));
const records = engine.parseDataset(dataset);
const disk = fs.readFileSync(path.join(root, "data", "dataset_synthetic.csv"), "utf8").trimEnd();
assert.strictEqual(dataset.trimEnd(), disk, "dataset JS harus identik dengan CSV C++");
assert.strictEqual(records.length, 30, "dataset harus 30 record");

function baseRecord(id) {
  return {
    id,
    nama: `Calon-V${id}`,
    wilayah: "REGION_04",
    pendapatan_per_kapita: 500001,
    tanggungan: 2,
    kondisi_rumah: "SEDERHANA_SEMI_PERMANEN",
    aset: "TERBATAS",
    bantuan_sosial: "TIDAK_MENERIMA",
    ipk: 3.5,
    prestasi: "PROVINSI",
    kontribusi: "SEDANG",
    generasi_pertama: "TIDAK",
    belum_pernah_beasiswa: "PERNAH",
    data_origin: "SYNTHETIC",
    seed: 42
  };
}

function vectorResult(source) {
  const generated = Object.assign({}, source);
  const status = engine.classify(generated);
  if (status.status !== "VALID") {
    return `${generated.id}|${status.status}|-|-|-|-|-`;
  }
  const single = engine.computeScores([generated]);
  const record = single.records[0];
  return `${generated.id}|VALID|${engine.formatScore(record.E)}|${engine.formatScore(record.P)}|` +
    `${engine.formatScore(record.R)}|${engine.formatScore(record.S)}|-`;
}

const vectors = [];

const v1 = baseRecord(101);
vectors.push(v1);

const v2 = baseRecord(102);
v2.bantuan_sosial = "TIDAK_DIKETAHUI";
vectors.push(v2);

const v3 = baseRecord(103);
v3.ipk = 4.5;
vectors.push(v3);

const v4 = baseRecord(104);
v4.prestasi = "KABUPATEN_TIDAK_DIKENAL";
vectors.push(v4);

const v5 = baseRecord(105);
v5.pendapatan_per_kapita = -1;
v5.bantuan_sosial = "TIDAK_DIKETAHUI";
vectors.push(v5);

const v6 = baseRecord(106);
v6.pendapatan_per_kapita = 500000;
v6.tanggungan = 6;
v6.kondisi_rumah = "TIDAK_LAYAK_DARURAT";
v6.aset = "TIDAK_ADA";
v6.bantuan_sosial = "MENERIMA";
v6.ipk = 4;
v6.prestasi = "NASIONAL_INTERNASIONAL";
v6.kontribusi = "TINGGI";
v6.generasi_pertama = "YA";
v6.belum_pernah_beasiswa = "BELUM_PERNAH";
vectors.push(v6);

const v7 = baseRecord(107);
v7.ipk = 0;
v7.prestasi = "TIDAK_ADA";
v7.kontribusi = "RENDAH";
vectors.push(v7);

const v8 = baseRecord(108);
v8.pendapatan_per_kapita = 4000001;
vectors.push(v8);

const v9 = baseRecord(109);
v9.kondisi_rumah = "PERMANEN_LAYAK";
v9.aset = "MEMADAI";
v9.prestasi = "INSTITUSI_PRODI";
vectors.push(v9);

const v10 = baseRecord(110);
v10.pendapatan_per_kapita = 0;
v10.ipk = 1;
v10.tanggungan = 0;
vectors.push(v10);

for (const vector of vectors) {
  console.log(vectorResult(vector));
}

const levels = [
  engine.wilayahScoreForLevel(1, 0),
  engine.wilayahScoreForLevel(2, 0),
  engine.wilayahScoreForLevel(2, 1),
  engine.wilayahScoreForLevel(3, 0),
  engine.wilayahScoreForLevel(3, 1),
  engine.wilayahScoreForLevel(3, 2),
  engine.wilayahScoreForLevel(6, 0),
  engine.wilayahScoreForLevel(6, 2),
  engine.wilayahScoreForLevel(6, 5)
];
console.log("WILAYAH_LEVELS " + levels.join(" "));

const computed = engine.computeScores(records);
const ranking = engine.buildRanking(computed);
assert.strictEqual(computed.summary.valid, 30, "semua record baseline VALID");
assert.strictEqual(ranking.length, 30, "ranking baseline 30 record");
assert.strictEqual(ranking[0].id, 1, "ranking baseline teratas ID 1");
assert.strictEqual(ranking[1].id, 30, "ranking baseline kedua ID 30");
assert.strictEqual(ranking[2].id, 13, "ranking baseline ketiga ID 13");

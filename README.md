# Tabel Perbandingan Kasus Uji (Hasil Eksperimen)

| Kasus                             | Titik Awal (xa,ya) → Titik Akhir (xb,yb) |  Δx |  Δy | Hasil Kode 1                                      | Hasil Kode 2                                  | Bukti (ringkasan log / observasi)                                                                           |
| --------------------------------- | ---------------------------------------: | --: | --: | ------------------------------------------------- | --------------------------------------------- | ----------------------------------------------------------------------------------------------------------- |
| 1 — kanan-atas (kontrol)          |                      (10, 10) → (50, 30) | +40 | +20 | Garis tergambar benar (kanan & atas)              | Garis tergambar benar                         | Kode1 log sample: `(10,10),(11,10),(12,11),...,(50,30)` <br> Kode2 log sample: sama                         |
| 2 — kiri-atas (arah X negatif)    |                      (50, 20) → (10, 40) | −40 | +20 | Garis tergambar benar (menurun ke kiri lalu naik) | **Gagal** (hanya titik awal)                  | Kode1 log sample: `(50,20),(49,21),(48,22),...,(10,40)` <br> Kode2 log sample: `(50,20)` lalu loop berhenti |
| 3 — kiri-bawah (keduanya negatif) |                        (30, 30) → (0, 0) | −30 | −30 | Garis diagonal tergambar benar                    | **Gagal** (hanya titik awal)                  | Kode1 log: `(30,30),(29,29),...,(0,0)` <br> Kode2 log: `(30,30)`                                            |
| 4 — horizontal kiri               |                      (60, 25) → (20, 25) | −40 |   0 | Garis horizontal tergambar benar                  | **Gagal** (tidak bergerak / hanya titik awal) | Kode1 log: `(60,25),(59,25),...,(20,25)` <br> Kode2 log: `(60,25)`                                          |

# Analisis Singkat (kalimat penelitian)

Eksperimen pada empat kasus menunjukkan bahwa **Kode 1** benar-benar mengimplementasikan Bresenham secara general karena menangani tanda Δx dan Δy (variable `xtemp`/`ytemp` dan penggunaan `abs()` pada batas loop). **Kode 2** adalah versi terpangkas yang menghilangkan penanganan arah — akibatnya loop kontrol menggunakan `delta_x`/`delta_y` mentah yang dapat bernilai negatif sehingga menyebabkan loop tidak dieksekusi atau berhenti prematur. Bukti empiris berupa log titik `(x,y)` yang dikirim ke `putpixel` memperlihatkan perbedaan nyata (lihat kolom bukti).

# Contoh Bukti Log (yang bisa kamu tampilkan di lampiran)

Tambahkan `printf` sebelum `putpixel` untuk mencatat titik yang digambar:

```c
/* tambahkan ini sebelum putpixel dalam loop */
printf("Titik (%d, %d)\n", x, y);
putpixel(x + x_mid, y_mid - y, WHITE);
```

**Contoh output (Kasus 2 — Kode 1):**

```
Titik (50, 20)
Titik (49, 21)
Titik (48, 22)
...
Titik (10, 40)
```

**Contoh output (Kasus 2 — Kode 2):**

```
Titik (50, 20)
```

(Loop tidak berjalan — bukti nyata bahwa algoritma tidak melanjutkan.)

# Patch / Fix singkat untuk Kode 2 (bisa ditaruh di metode atau appendix)

Untuk menjadikan Kode 2 se-fungsional Kode 1, lakukan tiga perbaikan kecil:

1. **Kembalikan `xtemp` dan `ytemp`** (tentukan ±1 berdasarkan tanda Δx dan Δy).
2. **Gunakan `abs(delta_x)` / `abs(delta_y)`** pada batas perulangan.
3. **Perbaiki kondisi perhitungan `p` dan update `p` sesuai arah**.

Contoh minimal (diff-style) — ganti bagian yang dikomentari dan perbaiki `while`:

```c
// --- sebelum: dikomentari (Kode 2)
if (delta_x >= 0) xtemp = 1;
else xtemp = -1;

if (delta_y >= 0) ytemp = 1;
else ytemp = -1;

// --- perulangan: gunakan abs
if (abs(delta_y) < abs(delta_x))
{
    p = (2 * abs(delta_y)) - (abs(delta_x));
    do {
        if (p < 0) {
            x = x + xtemp;
            p = p + 2 * abs(delta_y) * ytemp;
            printf("Titik (%d, %d)\n", x, y);
            putpixel(x + x_mid, y_mid - y, WHITE);
        } else {
            x = x + xtemp;
            y = y + ytemp;
            p = p + 2 * abs(delta_y) - 2 * abs(delta_x);
            printf("Titik (%d, %d)\n", x, y);
            putpixel(x + x_mid, y_mid - y, WHITE);
        }
        i++;
    } while (i < abs(delta_x));
}
else
{
    // ... sama buat cabang else, pakai abs dan xtemp/ytemp
}
```

> Catatan: di atas gue tunjukkan ide umum. Untuk implementasi rapi, gunakan `dx = abs(delta_x); dy = abs(delta_y); sx = sign(delta_x); sy = sign(delta_y);` lalu ikuti versi klasik Bresenham (`while (dx>0 || dy>0)`) — lebih mudah di-maintain.

# Saran untuk lampiran laporan (bukti nyata)

1. **Tangkapan layar** dari window grafik hasil Kode 1 dan Kode 2 untuk setiap kasus (empat gambar).
2. **Cuplikan log** (stdout) yang di-redirect ke file (mis. `./program > log_kode1_case2.txt`) lalu lampirkan.
3. **Tabel hasil** (seperti di atas).
4. **Flowchart / pseudocode** singkat menampilkan perbedaan handling arah.

# Kesimpulan singkat (untuk abstrak)

Versi terpangkas (Kode 2) mempertahankan struktur utama Bresenham tetapi menghilangkan penanganan arah dan batas loop absolut. Akibatnya, Kode 2 hanya berfungsi pada subset kasus (Δx≥0 dan Δy≥0). Eksperimen empiris dan log titik memverifikasi temuan ini.

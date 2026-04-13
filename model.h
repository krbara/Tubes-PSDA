#ifndef MODEL_H
#define MODEL_H

#include <QString>
#include <QVector>

// ═══════════════════════════════════════════════════════
//  Struct Film
//  Menyimpan informasi satu judul film
struct Film {
    int     id;           // ID unik film (auto-increment)
    QString judul;        // Judul film
    QString genre;        // Contoh: "Drama · Comedy"
    QString warnaBanner;  // QSS gradient untuk kartu tampilan
    int     hargaTiket;   // Harga per kursi (Rupiah)

    // Konstruktor default
    Film() : id(0), hargaTiket(0) {}

    // Konstruktor berparameter
    Film(int id, const QString &judul, const QString &genre,
         const QString &warnaBanner, int harga)
        : id(id), judul(judul), genre(genre),
          warnaBanner(warnaBanner), hargaTiket(harga) {}
};

// ═══════════════════════════════════════════════════════
//  Struct Transaksi
//  Menyimpan satu catatan pembelian tiket
// ═══════════════════════════════════════════════════════
struct Transaksi {
    int     idTransaksi;   // ID unik transaksi
    QString namaFilm;      // Nama film yang dibeli
    QString daftarKursi;   // Kursi yang dipilih, mis. "A1, B3"
    int     jumlahKursi;   // Banyak kursi
    int     totalBayar;    // Total harga dibayar
    QString waktu;         // Waktu transaksi (dd-MM-yyyy hh:mm:ss)

    Transaksi()
        : idTransaksi(0), jumlahKursi(0), totalBayar(0) {}

    Transaksi(int id, const QString &film, const QString &kursi,
              int jml, int total, const QString &waktu)
        : idTransaksi(id), namaFilm(film), daftarKursi(kursi),
          jumlahKursi(jml), totalBayar(total), waktu(waktu) {}
};

// ═══════════════════════════════════════════════════════
//  Akun login yang dikenali (hardcoded, tanpa DB)
//  role: "admin" atau "user"
// ═══════════════════════════════════════════════════════
struct AkunLogin {
    QString username;
    QString password;
    QString role;          // "admin" | "user"
};

#endif // MODEL_H

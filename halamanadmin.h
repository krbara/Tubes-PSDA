#ifndef HALAMANADMIN_H
#define HALAMANADMIN_H

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QTabWidget>

// ═══════════════════════════════════════════════════════
//  HalamanAdmin
//
//  Halaman khusus admin. Memiliki dua tab:
//    1. Manajemen Film  — CRUD (Create, Read, Update, Delete)
//    2. Riwayat Transaksi — Read semua transaksi user
//
//  Terdapat tombol Logout untuk kembali ke HalamanLogin.
// ═══════════════════════════════════════════════════════
class HalamanAdmin : public QWidget {
    Q_OBJECT

public:
    explicit HalamanAdmin(QWidget *parent = nullptr);

    // Dipanggil saat halaman admin ditampilkan (refresh data)
    void muatUlangData();

signals:
    void permintaanLogout();   // Kembali ke halaman login

private slots:
    // ── Manajemen film ───────────────────────────
    void onTambahFilm();        // Create
    void onPerbaruiFilm();      // Update
    void onHapusFilm();         // Delete
    void onPilihBarisTabel(int baris, int kolom); // Isi form dari tabel
    void onBersihkanForm();     // Kosongkan input form

    // ── Transaksi ────────────────────────────────
    void muatTabelTransaksi();

    // ── Logout ───────────────────────────────────
    void onLogout();

private:
    // ── Widget Tab Film ──────────────────────────
    QTableWidget *tabelFilm;
    QLineEdit    *inputJudul;
    QLineEdit    *inputGenre;
    QLineEdit    *inputWarnaBanner;
    QSpinBox     *inputHarga;
    QLabel       *labelPesanForm;    // Pesan validasi/error form
    QPushButton  *tombolTambah;
    QPushButton  *tombolPerbarui;
    QPushButton  *tombolHapus;
    QPushButton  *tombolBersihkan;
    int           idFilmDiedit;      // ID film yang sedang diedit (-1 jika baru)

    // ── Widget Tab Transaksi ─────────────────────
    QTableWidget *tabelTransaksi;

    // ── Setup ────────────────────────────────────
    void bangunTampilan();
    void terapkanGaya();

    // ── Helper ───────────────────────────────────
    void muatTabelFilm();           // Refresh isi tabel film
    void aturTombolEditMode(bool sedangEdit); // Atur aktif/nonaktif tombol
    bool validasiFormFilm();        // True jika input valid

    static QString formatRupiah(int nilai);
};

#endif // HALAMANADMIN_H

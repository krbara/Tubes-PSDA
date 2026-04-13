#include "mainwindow.h"

// ───────────────────────────────────────────────────────
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Absolute Cinema  —  Sistem Informasi Bioskop");
    resize(1080, 700);
    setMinimumSize(960, 620);

    // ── Inisialisasi navigator halaman ──────────
    tumpukanHalaman = new QStackedWidget(this);
    setCentralWidget(tumpukanHalaman);

    // ── Buat ketiga halaman ─────────────────────
    halamanLogin     = new HalamanLogin();
    halamanPemesanan = new HalamanPemesanan();
    halamanAdmin     = new HalamanAdmin();

    // Tambahkan ke stack (urutan = indeks)
    tumpukanHalaman->addWidget(halamanLogin);     // indeks 0
    tumpukanHalaman->addWidget(halamanPemesanan); // indeks 1
    tumpukanHalaman->addWidget(halamanAdmin);     // indeks 2

    // ── Koneksi sinyal antar halaman ────────────
    // Login berhasil → navigasi ke halaman sesuai role
    connect(halamanLogin, &HalamanLogin::loginBerhasil,
            this, &MainWindow::tampilkanHalamanSetelahLogin);

    // Logout dari halaman user → kembali ke login
    connect(halamanPemesanan, &HalamanPemesanan::permintaanLogout,
            this, &MainWindow::tampilkanHalamanLogin);

    // Logout dari halaman admin → kembali ke login
    connect(halamanAdmin, &HalamanAdmin::permintaanLogout,
            this, &MainWindow::tampilkanHalamanLogin);

    // Tampilkan halaman login sebagai awal
    tumpukanHalaman->setCurrentIndex(IDX_LOGIN);
}

// ───────────────────────────────────────────────────────
//  tampilkanHalamanSetelahLogin
//  Dipanggil setelah login berhasil dengan role tertentu
// ───────────────────────────────────────────────────────
void MainWindow::tampilkanHalamanSetelahLogin(const QString &role)
{
    if (role == "admin") {
        halamanAdmin->muatUlangData();
        tumpukanHalaman->setCurrentIndex(IDX_ADMIN);
    } else {
        // role == "user"
        halamanPemesanan->muatUlangFilm();
        tumpukanHalaman->setCurrentIndex(IDX_PEMESANAN);
    }
}

// ───────────────────────────────────────────────────────
//  tampilkanHalamanLogin
//  Dipanggil saat pengguna menekan Logout
// ───────────────────────────────────────────────────────
void MainWindow::tampilkanHalamanLogin()
{
    tumpukanHalaman->setCurrentIndex(IDX_LOGIN);
}

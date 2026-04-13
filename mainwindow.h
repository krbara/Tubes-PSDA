#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>

#include "halamanlogin.h"
#include "halamanpemesanan.h"
#include "halamanadmin.h"

// ═══════════════════════════════════════════════════════
//  MainWindow  —  Jendela utama aplikasi
//
//  Menggunakan QStackedWidget untuk berpindah antara 3 halaman:
//    0. HalamanLogin       (semua pengguna)
//    1. HalamanPemesanan   (role: user)
//    2. HalamanAdmin       (role: admin)
//
//  MainWindow menerima sinyal dari tiap halaman dan
//  menentukan halaman mana yang ditampilkan berikutnya.
// ═══════════════════════════════════════════════════════
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    // Dipanggil setelah login berhasil; role menentukan halaman tujuan
    void tampilkanHalamanSetelahLogin(const QString &role);

    // Dipanggil dari halaman user/admin saat logout
    void tampilkanHalamanLogin();

private:
    QStackedWidget    *tumpukanHalaman;   // Navigator halaman

    HalamanLogin      *halamanLogin;
    HalamanPemesanan  *halamanPemesanan;
    HalamanAdmin      *halamanAdmin;

    // Indeks halaman di dalam QStackedWidget
    static constexpr int IDX_LOGIN      = 0;
    static constexpr int IDX_PEMESANAN  = 1;
    static constexpr int IDX_ADMIN      = 2;
};

#endif // MAINWINDOW_H

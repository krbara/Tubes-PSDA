#ifndef HALAMANLOGIN_H
#define HALAMANLOGIN_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>

// ═══════════════════════════════════════════════════════
//  HalamanLogin
// ═══════════════════════════════════════════════════════
class HalamanLogin : public QWidget {
    Q_OBJECT

public:
    explicit HalamanLogin(QWidget *parent = nullptr);

signals:
    // Dipancarkan setelah login berhasil; membawa role
    void loginBerhasil(const QString &role);

private slots:
    void prosesLogin();      // Validasi input & autentikasi

private:
    // ── Widget ──────────────────────────────────
    QLineEdit  *inputUsername;
    QLineEdit  *inputPassword;
    QLabel     *labelPesan;     // Menampilkan error / pesan
    QPushButton *tombolMasuk;

    // ── Setup ───────────────────────────────────
    void bangunTampilan();
    void terapkanGaya();
};

#endif // HALAMANLOGIN_H

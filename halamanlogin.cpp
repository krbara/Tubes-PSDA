#include "halamanlogin.h"
#include "appdata.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

// ───────────────────────────────────────────────────────
HalamanLogin::HalamanLogin(QWidget *parent)
    : QWidget(parent)
{
    bangunTampilan();
    terapkanGaya();
}

// ───────────────────────────────────────────────────────
//  bangunTampilan  —  susun widget di layar
// ───────────────────────────────────────────────────────
void HalamanLogin::bangunTampilan()
{
    setObjectName("halamanLogin");

    // Layout utama: tengah layar secara vertikal
    QVBoxLayout *layoutUtama = new QVBoxLayout(this);
    layoutUtama->setAlignment(Qt::AlignCenter);
    layoutUtama->setSpacing(0);
    layoutUtama->setContentsMargins(0, 0, 0, 0);

    // ── Kotak login (kartu putih di tengah) ─────
    QFrame *kartuLogin = new QFrame();
    kartuLogin->setObjectName("kartuLogin");
    kartuLogin->setFixedWidth(380);

    QVBoxLayout *layoutKartu = new QVBoxLayout(kartuLogin);
    layoutKartu->setContentsMargins(36, 36, 36, 36);
    layoutKartu->setSpacing(0);

    // Ikon + judul
    QLabel *ikon = new QLabel("▣");
    ikon->setObjectName("loginIkon");
    ikon->setAlignment(Qt::AlignCenter);
    layoutKartu->addWidget(ikon);

    layoutKartu->addSpacing(6);

    QLabel *labelJudul = new QLabel("Absolute Cinema");
    labelJudul->setObjectName("loginJudul");
    labelJudul->setAlignment(Qt::AlignCenter);
    layoutKartu->addWidget(labelJudul);

    QLabel *labelSubjudul = new QLabel("SISTEM INFORMASI BIOSKOP");
    labelSubjudul->setObjectName("loginSubjudul");
    labelSubjudul->setAlignment(Qt::AlignCenter);
    layoutKartu->addWidget(labelSubjudul);

    layoutKartu->addSpacing(28);

    // Garis pemisah
    QFrame *garis = new QFrame();
    garis->setFrameShape(QFrame::HLine);
    garis->setObjectName("loginGaris");
    layoutKartu->addWidget(garis);

    layoutKartu->addSpacing(24);

    // Label + field Username
    QLabel *lblUsername = new QLabel("USERNAME");
    lblUsername->setObjectName("loginFieldLabel");
    layoutKartu->addWidget(lblUsername);
    layoutKartu->addSpacing(6);

    inputUsername = new QLineEdit();
    inputUsername->setObjectName("loginInput");
    inputUsername->setPlaceholderText("Masukkan username...");
    inputUsername->setFixedHeight(42);
    layoutKartu->addWidget(inputUsername);

    layoutKartu->addSpacing(14);

    // Label + field Password
    QLabel *lblPassword = new QLabel("PASSWORD");
    lblPassword->setObjectName("loginFieldLabel");
    layoutKartu->addWidget(lblPassword);
    layoutKartu->addSpacing(6);

    inputPassword = new QLineEdit();
    inputPassword->setObjectName("loginInput");
    inputPassword->setPlaceholderText("Masukkan password...");
    inputPassword->setEchoMode(QLineEdit::Password);
    inputPassword->setFixedHeight(42);
    layoutKartu->addWidget(inputPassword);

    layoutKartu->addSpacing(8);

    // Label pesan error/info
    labelPesan = new QLabel("");
    labelPesan->setObjectName("loginPesan");
    labelPesan->setAlignment(Qt::AlignCenter);
    labelPesan->setWordWrap(true);
    labelPesan->setFixedHeight(20);
    layoutKartu->addWidget(labelPesan);

    layoutKartu->addSpacing(16);

    // Tombol Masuk
    tombolMasuk = new QPushButton("Masuk  →");
    tombolMasuk->setObjectName("tombolMasuk");
    tombolMasuk->setFixedHeight(44);
    layoutKartu->addWidget(tombolMasuk);

    layoutKartu->addSpacing(20);

    layoutUtama->addWidget(kartuLogin, 0, Qt::AlignCenter);

    // ── Koneksi sinyal ───────────────────────────
    connect(tombolMasuk, &QPushButton::clicked,
            this, &HalamanLogin::prosesLogin);

    // Tekan Enter di field password juga memicu login
    connect(inputPassword, &QLineEdit::returnPressed,
            this, &HalamanLogin::prosesLogin);
    connect(inputUsername, &QLineEdit::returnPressed,
            this, &HalamanLogin::prosesLogin);
}

// ───────────────────────────────────────────────────────
//  prosesLogin  —  validasi username & password
// ───────────────────────────────────────────────────────
void HalamanLogin::prosesLogin()
{
    QString username = inputUsername->text().trimmed();
    QString password = inputPassword->text();

    // Validasi field kosong
    if (username.isEmpty() || password.isEmpty()) {
        labelPesan->setStyleSheet("color: #D05030;");
        labelPesan->setText("Username dan password tidak boleh kosong.");
        return;
    }

    // Cek ke AppData
    QString role;
    if (AppData::instance().validasiLogin(username, password, role)) {
        // Simpan sesi aktif
        AppData::instance().usernameSesiAktif = username;
        AppData::instance().roleSesiAktif     = role;

        labelPesan->setStyleSheet("color: #2A7A50;");
        labelPesan->setText("Login berhasil! Memuat...");

        emit loginBerhasil(role);
    } else {
        labelPesan->setStyleSheet("color: #D05030;");
        labelPesan->setText("Username atau password salah.");
        inputPassword->clear();
        inputPassword->setFocus();
    }
}

// ───────────────────────────────────────────────────────
//  terapkanGaya  —  QSS stylesheet halaman login
// ───────────────────────────────────────────────────────
void HalamanLogin::terapkanGaya()
{
    setStyleSheet(R"(
/* ── Latar belakang halaman login ─────── */
QWidget#halamanLogin {
    background: qlineargradient(x1:0,y1:0,x2:1,y2:1,
        stop:0 #1A2030, stop:1 #2A3848);
}

/* ── Kartu login ───────────────────────── */
QFrame#kartuLogin {
    background-color: #F5F6F8;
    border-radius: 18px;
    border: 1px solid #D0D3DC;
}

/* ── Ikon ──────────────────────────────── */
QLabel#loginIkon {
    font-size: 40px;
    color: #3A7A58;
    background: transparent;
}

/* ── Judul ─────────────────────────────── */
QLabel#loginJudul {
    font-size: 22px;
    font-weight: 700;
    color: #1E2532;
    background: transparent;
    letter-spacing: 1px;
}

QLabel#loginSubjudul {
    font-size: 9px;
    color: #9298A8;
    letter-spacing: 2px;
    background: transparent;
}

/* ── Garis pemisah ─────────────────────── */
QFrame#loginGaris {
    background-color: #D8DBE4;
    border: none;
    max-height: 1px;
}

/* ── Label field ───────────────────────── */
QLabel#loginFieldLabel {
    font-size: 9px;
    font-weight: 700;
    color: #9298A8;
    letter-spacing: 2px;
    background: transparent;
}

/* ── Input field ───────────────────────── */
QLineEdit#loginInput {
    background-color: #FFFFFF;
    border: 1px solid #C8CCD8;
    border-radius: 9px;
    padding: 0 12px;
    font-size: 13px;
    color: #1E2532;
}
QLineEdit#loginInput:focus {
    border-color: #3A7A58;
    background-color: #F0F8F3;
}

/* ── Pesan error/sukses ────────────────── */
QLabel#loginPesan {
    font-size: 11px;
    background: transparent;
}

/* ── Tombol masuk ──────────────────────── */
QPushButton#tombolMasuk {
    background-color: #3A7A58;
    color: #FFFFFF;
    border: none;
    border-radius: 10px;
    font-size: 14px;
    font-weight: 700;
    letter-spacing: 0.5px;
}
QPushButton#tombolMasuk:hover  { background-color: #2E6A48; }
QPushButton#tombolMasuk:pressed { background-color: #245A3C; }

/* ── Hint akun demo ────────────────────── */
QLabel#loginHint {
    font-size: 10px;
    color: #B0B4C0;
    background: transparent;
}
    )");
}

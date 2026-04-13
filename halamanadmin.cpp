#include "halamanadmin.h"
#include "appdata.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QHeaderView>
#include <QLocale>
#include <QMessageBox>

// ───────────────────────────────────────────────────────
QString HalamanAdmin::formatRupiah(int nilai) {
    return "Rp " + QLocale(QLocale::Indonesian).toString(nilai);
}

// ───────────────────────────────────────────────────────
HalamanAdmin::HalamanAdmin(QWidget *parent)
    : QWidget(parent), idFilmDiedit(-1)
{
    terapkanGaya();
    bangunTampilan();
}

// ───────────────────────────────────────────────────────
//  muatUlangData  —  dipanggil setiap kali tab admin aktif
// ───────────────────────────────────────────────────────
void HalamanAdmin::muatUlangData() {
    muatTabelFilm();
    muatTabelTransaksi();
}

// ───────────────────────────────────────────────────────
//  bangunTampilan
// ───────────────────────────────────────────────────────
void HalamanAdmin::bangunTampilan() {
    setObjectName("halamanAdmin");

    QVBoxLayout *layoutAkar = new QVBoxLayout(this);
    layoutAkar->setSpacing(0);
    layoutAkar->setContentsMargins(0, 0, 0, 0);

    // ══════════════════════════════════════════
    //  HEADER
    // ══════════════════════════════════════════
    {
        QWidget *header = new QWidget();
        header->setObjectName("appHeader");
        header->setFixedHeight(62);

        QHBoxLayout *hl = new QHBoxLayout(header);
        hl->setContentsMargins(24, 0, 24, 0);
        hl->setSpacing(12);

        QLabel *ikon = new QLabel("▣");
        ikon->setObjectName("headerIkon");

        QVBoxLayout *kotakJudul = new QVBoxLayout();
        kotakJudul->setSpacing(2);
        QLabel *namaApp = new QLabel("Absolute Cinema");
        namaApp->setObjectName("appNama");
        QLabel *subApp  = new QLabel("PANEL ADMINISTRATOR");
        subApp->setObjectName("appSub");
        kotakJudul->addWidget(namaApp);
        kotakJudul->addWidget(subApp);

        QLabel *labelSesi = new QLabel(
            "🔑  " + AppData::instance().usernameSesiAktif + "  (Admin)");
        labelSesi->setObjectName("headerSesi");

        QLabel *badge = new QLabel("  ADMIN  ");
        badge->setObjectName("headerBadgeAdmin");

        QPushButton *tombolLogout = new QPushButton("Logout");
        tombolLogout->setObjectName("tombolLogoutHeader");
        tombolLogout->setFixedHeight(34);
        tombolLogout->setMinimumWidth(80);

        hl->addWidget(ikon);
        hl->addLayout(kotakJudul);
        hl->addStretch();
        hl->addWidget(labelSesi);
        hl->addSpacing(16);
        hl->addWidget(badge);
        hl->addSpacing(12);
        hl->addWidget(tombolLogout);

        layoutAkar->addWidget(header);

        QFrame *garisHeader = new QFrame();
        garisHeader->setObjectName("garisHeaderAdmin");
        garisHeader->setFrameShape(QFrame::HLine);
        garisHeader->setFixedHeight(2);
        layoutAkar->addWidget(garisHeader);

        connect(tombolLogout, &QPushButton::clicked,
                this, &HalamanAdmin::onLogout);
    }

    // ══════════════════════════════════════════
    //  TAB WIDGET
    // ══════════════════════════════════════════
    QTabWidget *tabWidget = new QTabWidget();
    tabWidget->setObjectName("adminTabWidget");

    // ── TAB 1: Manajemen Film ──────────────────
    {
        QWidget *tabFilm = new QWidget();
        QHBoxLayout *hl = new QHBoxLayout(tabFilm);
        hl->setContentsMargins(20, 20, 20, 20);
        hl->setSpacing(20);

        // Panel kiri: tabel film
        QWidget *panelTabel = new QWidget();
        QVBoxLayout *vt = new QVBoxLayout(panelTabel);
        vt->setContentsMargins(0, 0, 0, 0);
        vt->setSpacing(10);

        QLabel *lblTabel = new QLabel("DAFTAR FILM");
        lblTabel->setObjectName("adminSectionLabel");
        vt->addWidget(lblTabel);

        tabelFilm = new QTableWidget();
        tabelFilm->setObjectName("adminTabel");
        tabelFilm->setColumnCount(4);
        tabelFilm->setHorizontalHeaderLabels(
            {"ID", "Judul Film", "Genre", "Harga / Kursi"});
        tabelFilm->horizontalHeader()->setSectionResizeMode(
            1, QHeaderView::Stretch);
        tabelFilm->horizontalHeader()->setSectionResizeMode(
            2, QHeaderView::Stretch);
        tabelFilm->setSelectionBehavior(QAbstractItemView::SelectRows);
        tabelFilm->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tabelFilm->setColumnWidth(0, 50);
        tabelFilm->setColumnWidth(3, 130);
        vt->addWidget(tabelFilm, 1);

        hl->addWidget(panelTabel, 3);

        // Panel kanan: form CRUD
        QFrame *panelForm = new QFrame();
        panelForm->setObjectName("adminPanelForm");
        panelForm->setFixedWidth(300);

        QVBoxLayout *vf = new QVBoxLayout(panelForm);
        vf->setContentsMargins(20, 20, 20, 20);
        vf->setSpacing(10);

        QLabel *lblForm = new QLabel("FORM FILM");
        lblForm->setObjectName("adminSectionLabel");
        vf->addWidget(lblForm);

        // Field Judul
        QLabel *lblJudul = new QLabel("Judul Film");
        lblJudul->setObjectName("adminFieldLabel");
        vf->addWidget(lblJudul);
        inputJudul = new QLineEdit();
        inputJudul->setObjectName("adminInput");
        inputJudul->setPlaceholderText("Masukkan judul film...");
        inputJudul->setFixedHeight(38);
        vf->addWidget(inputJudul);

        // Field Genre
        QLabel *lblGenre = new QLabel("Genre");
        lblGenre->setObjectName("adminFieldLabel");
        vf->addWidget(lblGenre);
        inputGenre = new QLineEdit();
        inputGenre->setObjectName("adminInput");
        inputGenre->setPlaceholderText("Cth: Drama · Comedy");
        inputGenre->setFixedHeight(38);
        vf->addWidget(inputGenre);

        // Field Warna Banner
        QLabel *lblWarna = new QLabel("Warna Banner (QSS gradient)");
        lblWarna->setObjectName("adminFieldLabel");
        vf->addWidget(lblWarna);
        inputWarnaBanner = new QLineEdit();
        inputWarnaBanner->setObjectName("adminInput");
        inputWarnaBanner->setPlaceholderText(
            "qlineargradient(x1:0,y1:0,...)");
        inputWarnaBanner->setFixedHeight(38);
        // Default gradient biru
        inputWarnaBanner->setText(
            "qlineargradient(x1:0,y1:0,x2:1,y2:1,"
            "stop:0 #1E3A4A,stop:1 #2E6A8A)");
        vf->addWidget(inputWarnaBanner);

        // Field Harga
        QLabel *lblHarga = new QLabel("Harga Tiket (Rupiah)");
        lblHarga->setObjectName("adminFieldLabel");
        vf->addWidget(lblHarga);
        inputHarga = new QSpinBox();
        inputHarga->setObjectName("adminSpinBox");
        inputHarga->setRange(0, 1000000);
        inputHarga->setSingleStep(5000);
        inputHarga->setValue(40000);
        inputHarga->setFixedHeight(38);
        vf->addWidget(inputHarga);

        vf->addSpacing(4);

        // Label pesan validasi
        labelPesanForm = new QLabel("");
        labelPesanForm->setObjectName("adminPesanForm");
        labelPesanForm->setWordWrap(true);
        vf->addWidget(labelPesanForm);

        vf->addSpacing(4);

        // Baris tombol Create & Bersihkan
        QHBoxLayout *hBaris1 = new QHBoxLayout();
        tombolTambah = new QPushButton("+ Tambah Film");
        tombolTambah->setObjectName("tombolTambah");
        tombolTambah->setFixedHeight(38);
        tombolBersihkan = new QPushButton("Bersihkan");
        tombolBersihkan->setObjectName("tombolBersihkan");
        tombolBersihkan->setFixedHeight(38);
        hBaris1->addWidget(tombolTambah, 2);
        hBaris1->addWidget(tombolBersihkan, 1);
        vf->addLayout(hBaris1);

        // Baris tombol Update & Delete
        QHBoxLayout *hBaris2 = new QHBoxLayout();
        tombolPerbarui = new QPushButton("✎  Perbarui");
        tombolPerbarui->setObjectName("tombolPerbarui");
        tombolPerbarui->setFixedHeight(38);
        tombolPerbarui->setEnabled(false);
        tombolHapus = new QPushButton("✕  Hapus");
        tombolHapus->setObjectName("tombolHapus");
        tombolHapus->setFixedHeight(38);
        tombolHapus->setEnabled(false);
        hBaris2->addWidget(tombolPerbarui);
        hBaris2->addWidget(tombolHapus);
        vf->addLayout(hBaris2);

        vf->addStretch();

        // Info petunjuk
        QLabel *lblInfo = new QLabel(
            "Klik baris pada tabel untuk\nmengisi form edit/hapus.");
        lblInfo->setObjectName("adminInfoLabel");
        lblInfo->setAlignment(Qt::AlignCenter);
        vf->addWidget(lblInfo);

        hl->addWidget(panelForm);

        // Koneksi sinyal manajemen film
        connect(tabelFilm, &QTableWidget::cellClicked,
                this, &HalamanAdmin::onPilihBarisTabel);
        connect(tombolTambah,    &QPushButton::clicked,
                this, &HalamanAdmin::onTambahFilm);
        connect(tombolPerbarui,  &QPushButton::clicked,
                this, &HalamanAdmin::onPerbaruiFilm);
        connect(tombolHapus,     &QPushButton::clicked,
                this, &HalamanAdmin::onHapusFilm);
        connect(tombolBersihkan, &QPushButton::clicked,
                this, &HalamanAdmin::onBersihkanForm);

        tabWidget->addTab(tabFilm, "Manajemen Film");
    }

    // ── TAB 2: Riwayat Transaksi ───────────────
    {
        QWidget *tabTransaksi = new QWidget();
        QVBoxLayout *vt = new QVBoxLayout(tabTransaksi);
        vt->setContentsMargins(20, 20, 20, 20);
        vt->setSpacing(10);

        QLabel *lblJudul = new QLabel("RIWAYAT TRANSAKSI");
        lblJudul->setObjectName("adminSectionLabel");
        vt->addWidget(lblJudul);

        tabelTransaksi = new QTableWidget();
        tabelTransaksi->setObjectName("adminTabel");
        tabelTransaksi->setColumnCount(6);
        tabelTransaksi->setHorizontalHeaderLabels(
            {"ID", "Film", "Kursi", "Jml Kursi", "Total Bayar", "Waktu"});
        tabelTransaksi->horizontalHeader()->setSectionResizeMode(
            1, QHeaderView::Stretch);
        tabelTransaksi->horizontalHeader()->setSectionResizeMode(
            2, QHeaderView::Stretch);
        tabelTransaksi->horizontalHeader()->setSectionResizeMode(
            5, QHeaderView::Stretch);
        tabelTransaksi->setSelectionBehavior(QAbstractItemView::SelectRows);
        tabelTransaksi->setEditTriggers(QAbstractItemView::NoEditTriggers);
        tabelTransaksi->setColumnWidth(0, 50);
        tabelTransaksi->setColumnWidth(3, 80);
        tabelTransaksi->setColumnWidth(4, 130);
        vt->addWidget(tabelTransaksi, 1);

        tabWidget->addTab(tabTransaksi, "📋  Riwayat Transaksi");
    }

    layoutAkar->addWidget(tabWidget, 1);
    layoutAkar->setContentsMargins(0, 0, 0, 0);
}

// ───────────────────────────────────────────────────────
//  muatTabelFilm  —  Read: tampilkan semua film ke tabel
// ───────────────────────────────────────────────────────
void HalamanAdmin::muatTabelFilm() {
    const QVector<Film> &daftar = AppData::instance().daftarFilm;
    tabelFilm->setRowCount(daftar.size());

    for (int i = 0; i < daftar.size(); ++i) {
        const Film &f = daftar[i];
        tabelFilm->setItem(i, 0,
                           new QTableWidgetItem(QString::number(f.id)));
        tabelFilm->setItem(i, 1,
                           new QTableWidgetItem(f.judul));
        tabelFilm->setItem(i, 2,
                           new QTableWidgetItem(f.genre));
        tabelFilm->setItem(i, 3,
                           new QTableWidgetItem(formatRupiah(f.hargaTiket)));

        // Teks di tengah untuk kolom ID dan harga
        tabelFilm->item(i, 0)->setTextAlignment(Qt::AlignCenter);
        tabelFilm->item(i, 3)->setTextAlignment(Qt::AlignCenter);
    }
}

// ───────────────────────────────────────────────────────
//  muatTabelTransaksi  —  Read: tampilkan riwayat
// ───────────────────────────────────────────────────────
void HalamanAdmin::muatTabelTransaksi() {
    const QVector<Transaksi> &daftar =
        AppData::instance().daftarTransaksi;
    tabelTransaksi->setRowCount(daftar.size());

    for (int i = 0; i < daftar.size(); ++i) {
        const Transaksi &t = daftar[i];
        tabelTransaksi->setItem(i, 0,
                                new QTableWidgetItem(QString::number(t.idTransaksi)));
        tabelTransaksi->setItem(i, 1,
                                new QTableWidgetItem(t.namaFilm));
        tabelTransaksi->setItem(i, 2,
                                new QTableWidgetItem(t.daftarKursi));
        tabelTransaksi->setItem(i, 3,
                                new QTableWidgetItem(QString::number(t.jumlahKursi)));
        tabelTransaksi->setItem(i, 4,
                                new QTableWidgetItem(formatRupiah(t.totalBayar)));
        tabelTransaksi->setItem(i, 5,
                                new QTableWidgetItem(t.waktu));

        tabelTransaksi->item(i, 0)->setTextAlignment(Qt::AlignCenter);
        tabelTransaksi->item(i, 3)->setTextAlignment(Qt::AlignCenter);
        tabelTransaksi->item(i, 4)->setTextAlignment(Qt::AlignCenter);
    }
}

// ───────────────────────────────────────────────────────
//  validasiFormFilm  —  cek input form tidak kosong
// ───────────────────────────────────────────────────────
bool HalamanAdmin::validasiFormFilm() {
    if (inputJudul->text().trimmed().isEmpty()) {
        labelPesanForm->setStyleSheet("color: #D05030;");
        labelPesanForm->setText("Judul film tidak boleh kosong.");
        return false;
    }
    if (inputGenre->text().trimmed().isEmpty()) {
        labelPesanForm->setStyleSheet("color: #D05030;");
        labelPesanForm->setText("Genre tidak boleh kosong.");
        return false;
    }
    if (inputHarga->value() == 0) {
        labelPesanForm->setStyleSheet("color: #D05030;");
        labelPesanForm->setText("Harga tiket tidak boleh nol.");
        return false;
    }
    labelPesanForm->setText("");
    return true;
}

// ───────────────────────────────────────────────────────
//  aturTombolEditMode  —  aktif/nonaktif tombol CRUD
// ───────────────────────────────────────────────────────
void HalamanAdmin::aturTombolEditMode(bool sedangEdit) {
    tombolTambah->setEnabled(!sedangEdit);
    tombolPerbarui->setEnabled(sedangEdit);
    tombolHapus->setEnabled(sedangEdit);
}

// ───────────────────────────────────────────────────────
//  SLOT: onPilihBarisTabel  —  isi form dari baris dipilih
// ───────────────────────────────────────────────────────
void HalamanAdmin::onPilihBarisTabel(int baris, int /*kolom*/) {
    if (baris < 0 || baris >= AppData::instance().daftarFilm.size())
        return;

    const Film &f = AppData::instance().daftarFilm[baris];
    idFilmDiedit = f.id;

    inputJudul->setText(f.judul);
    inputGenre->setText(f.genre);
    inputWarnaBanner->setText(f.warnaBanner);
    inputHarga->setValue(f.hargaTiket);

    labelPesanForm->setText("");
    aturTombolEditMode(true);
}

// ───────────────────────────────────────────────────────
//  SLOT: onBersihkanForm  —  kosongkan form & mode baru
// ───────────────────────────────────────────────────────
void HalamanAdmin::onBersihkanForm() {
    idFilmDiedit = -1;
    inputJudul->clear();
    inputGenre->clear();
    inputWarnaBanner->setText(
        "qlineargradient(x1:0,y1:0,x2:1,y2:1,"
        "stop:0 #1E3A4A,stop:1 #2E6A8A)");
    inputHarga->setValue(40000);
    labelPesanForm->setText("");
    tabelFilm->clearSelection();
    aturTombolEditMode(false);
}

// ───────────────────────────────────────────────────────
//  SLOT: onTambahFilm  —  CREATE
// ───────────────────────────────────────────────────────
void HalamanAdmin::onTambahFilm() {
    if (!validasiFormFilm()) return;

    Film filmBaru(
        AppData::instance().idFilmBerikutnya++,
        inputJudul->text().trimmed(),
        inputGenre->text().trimmed(),
        inputWarnaBanner->text().trimmed(),
        inputHarga->value()
        );

    AppData::instance().daftarFilm.append(filmBaru);
    AppData::instance().urutkanFilmAZ(); // tetap urut A-Z
    AppData::instance().simpanSemuaFilm(); // simpan ke file JSON

    labelPesanForm->setStyleSheet("color: #2A7A50;");
    labelPesanForm->setText(
        "Film \"" + filmBaru.judul + "\" berhasil ditambahkan.");

    muatTabelFilm();
    onBersihkanForm();
}

// ───────────────────────────────────────────────────────
//  SLOT: onPerbaruiFilm  —  UPDATE
// ───────────────────────────────────────────────────────
void HalamanAdmin::onPerbaruiFilm() {
    if (idFilmDiedit < 0) return;
    if (!validasiFormFilm()) return;

    // Cari film berdasarkan ID
    QVector<Film> &daftar = AppData::instance().daftarFilm;
    for (Film &f : daftar) {
        if (f.id == idFilmDiedit) {
            f.judul       = inputJudul->text().trimmed();
            f.genre       = inputGenre->text().trimmed();
            f.warnaBanner = inputWarnaBanner->text().trimmed();
            f.hargaTiket  = inputHarga->value();
            break;
        }
    }

    AppData::instance().urutkanFilmAZ();
    AppData::instance().simpanSemuaFilm(); // simpan ke file JSON

    labelPesanForm->setStyleSheet("color: #2A7A50;");
    labelPesanForm->setText("Film berhasil diperbarui.");

    muatTabelFilm();
    onBersihkanForm();
}

// ───────────────────────────────────────────────────────
//  SLOT: onHapusFilm  —  DELETE
// ───────────────────────────────────────────────────────
void HalamanAdmin::onHapusFilm() {
    if (idFilmDiedit < 0) return;

    // Konfirmasi sebelum menghapus
    QMessageBox::StandardButton konfirmasi = QMessageBox::question(
        this,
        "Konfirmasi Hapus",
        "Yakin ingin menghapus film ini?",
        QMessageBox::Yes | QMessageBox::No
        );

    if (konfirmasi != QMessageBox::Yes) return;

    // Hapus dari vector
    QVector<Film> &daftar = AppData::instance().daftarFilm;
    for (int i = 0; i < daftar.size(); ++i) {
        if (daftar[i].id == idFilmDiedit) {
            daftar.removeAt(i);
            break;
        }
    }

    labelPesanForm->setStyleSheet("color: #2A7A50;");
    labelPesanForm->setText("Film berhasil dihapus.");
    AppData::instance().simpanSemuaFilm(); // simpan ke file JSON

    muatTabelFilm();
    onBersihkanForm();
}

// ───────────────────────────────────────────────────────
//  SLOT: onLogout
// ───────────────────────────────────────────────────────
void HalamanAdmin::onLogout() {
    onBersihkanForm();
    emit permintaanLogout();
}

// ───────────────────────────────────────────────────────
//  terapkanGaya  —  QSS stylesheet halaman admin
// ───────────────────────────────────────────────────────
void HalamanAdmin::terapkanGaya() {
    setStyleSheet(R"(
/* ── Base ──────────────────────────────── */
QWidget {
    background-color: #F5F6F8;
    color: #1E2532;
    font-family: "Segoe UI", "Helvetica Neue", Arial;
    font-size: 13px;
}

/* ── Header admin ───────────────────────── */
QWidget#appHeader { background-color: #1A2038; }
QLabel#headerIkon {
    font-size: 22px; color: #7EA8D8;
    background: transparent; min-width: 28px;
}
QLabel#appNama {
    font-size: 18px; font-weight: 700; color: #E8EDF5;
    letter-spacing: 1px; background: transparent;
}
QLabel#appSub {
    font-size: 9px; color: rgba(232,237,245,0.35);
    letter-spacing: 1.5px; background: transparent;
}
QLabel#headerSesi {
    font-size: 11px; color: rgba(232,237,245,0.7);
    background: transparent;
}
QLabel#headerBadgeAdmin {
    font-size: 9px; font-weight: 700; letter-spacing: 2.5px;
    background-color: #3A5A9A; color: #E8F0FF;
    border-radius: 14px; padding: 5px 16px;
}
QFrame#garisHeaderAdmin {
    background-color: #3A5A9A; border: none;
}

/* ── Tombol logout ──────────────────────── */
QPushButton#tombolLogoutHeader {
    background-color: rgba(255,255,255,0.1);
    color: #E8EDF5; border: 1px solid rgba(255,255,255,0.2);
    border-radius: 8px; font-size: 11px; font-weight: 600;
    padding: 0 12px;
}
QPushButton#tombolLogoutHeader:hover {
    background-color: rgba(255,255,255,0.18);
}

/* ── Tab widget ─────────────────────────── */
QTabWidget#adminTabWidget::pane {
    border: none;
    background-color: #F5F6F8;
}
QTabWidget#adminTabWidget QTabBar::tab {
    background-color: #E8EAF0;
    color: #6A7088;
    border: none;
    padding: 10px 24px;
    font-size: 12px;
    font-weight: 600;
    border-bottom: 2px solid transparent;
}
QTabWidget#adminTabWidget QTabBar::tab:selected {
    background-color: #F5F6F8;
    color: #3A5A9A;
    border-bottom: 2px solid #3A5A9A;
}
QTabWidget#adminTabWidget QTabBar::tab:hover {
    background-color: #EEF0F8;
    color: #2A3A7A;
}

/* ── Section label ──────────────────────── */
QLabel#adminSectionLabel {
    font-size: 9px; font-weight: 700; color: #9298A8;
    letter-spacing: 2px; background: transparent;
}

/* ── Tabel ──────────────────────────────── */
QTableWidget#adminTabel {
    background-color: #FFFFFF;
    border: 1px solid #D0D3DC;
    border-radius: 10px;
    gridline-color: #ECEEF2;
    selection-background-color: #E8F0FF;
    selection-color: #1E2532;
    font-size: 12px;
}
QTableWidget#adminTabel QHeaderView::section {
    background-color: #ECEEF2;
    color: #6A7088;
    font-size: 10px;
    font-weight: 700;
    letter-spacing: 1px;
    border: none;
    padding: 8px 12px;
}
QTableWidget#adminTabel::item {
    padding: 6px 10px;
}
QTableWidget#adminTabel::item:selected {
    background-color: #E0E8FF;
}

/* ── Panel form ─────────────────────────── */
QFrame#adminPanelForm {
    background-color: #ECEEF2;
    border: 1px solid #D0D3DC;
    border-radius: 12px;
}

/* ── Label field form ───────────────────── */
QLabel#adminFieldLabel {
    font-size: 10px; font-weight: 600; color: #6A7088;
    background: transparent;
}

/* ── Input form ─────────────────────────── */
QLineEdit#adminInput {
    background-color: #FFFFFF;
    border: 1px solid #C8CCD8;
    border-radius: 8px;
    padding: 0 10px;
    font-size: 12px;
    color: #1E2532;
}
QLineEdit#adminInput:focus {
    border-color: #3A5A9A;
    background-color: #F0F4FF;
}

/* ── SpinBox ────────────────────────────── */
QSpinBox#adminSpinBox {
    background-color: #FFFFFF;
    border: 1px solid #C8CCD8;
    border-radius: 8px;
    padding: 0 10px;
    font-size: 12px;
    color: #1E2532;
}
QSpinBox#adminSpinBox:focus { border-color: #3A5A9A; }

/* ── Pesan form ─────────────────────────── */
QLabel#adminPesanForm {
    font-size: 11px; background: transparent; min-height: 18px;
}

/* ── Info label ─────────────────────────── */
QLabel#adminInfoLabel {
    font-size: 10px; color: #B0B4C0;
    background: transparent;
}

/* ── Tombol Tambah ──────────────────────── */
QPushButton#tombolTambah {
    background-color: #3A5A9A; color: #FFFFFF;
    border: none; border-radius: 8px;
    font-size: 12px; font-weight: 700;
}
QPushButton#tombolTambah:hover  { background-color: #2E4A8A; }
QPushButton#tombolTambah:pressed { background-color: #243A78; }
QPushButton#tombolTambah:disabled {
    background-color: #C8CCD8; color: #9298A8;
}

/* ── Tombol Bersihkan ───────────────────── */
QPushButton#tombolBersihkan {
    background-color: #D4D8E2; color: #4A5268;
    border: 1px solid #BEC3D0; border-radius: 8px;
    font-size: 12px; font-weight: 600;
}
QPushButton#tombolBersihkan:hover { background-color: #C4C9D8; }

/* ── Tombol Perbarui ────────────────────── */
QPushButton#tombolPerbarui {
    background-color: #3A7A58; color: #FFFFFF;
    border: none; border-radius: 8px;
    font-size: 12px; font-weight: 700;
}
QPushButton#tombolPerbarui:hover   { background-color: #2E6A48; }
QPushButton#tombolPerbarui:pressed { background-color: #245A3C; }
QPushButton#tombolPerbarui:disabled {
    background-color: #C8CCD8; color: #9298A8;
}

/* ── Tombol Hapus ───────────────────────── */
QPushButton#tombolHapus {
    background-color: #A03030; color: #FFFFFF;
    border: none; border-radius: 8px;
    font-size: 12px; font-weight: 700;
}
QPushButton#tombolHapus:hover   { background-color: #8A2424; }
QPushButton#tombolHapus:pressed { background-color: #6E1A1A; }
QPushButton#tombolHapus:disabled {
    background-color: #C8CCD8; color: #9298A8;
}

/* ── Scrollbar ──────────────────────────── */
QScrollBar:vertical {
    background: #ECEEF2; width: 6px; border-radius: 3px;
}
QScrollBar::handle:vertical {
    background: #C0C4D0; border-radius: 3px; min-height: 20px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
    )");
}
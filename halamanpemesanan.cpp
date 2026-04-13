#include "halamanpemesanan.h"
#include "appdata.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QDateTime>
#include <QLocale>

// ───────────────────────────────────────────────────────
//  Helper: format angka ke Rupiah
// ───────────────────────────────────────────────────────
QString HalamanPemesanan::formatRupiah(int nilai) {
    return "Rp " + QLocale(QLocale::Indonesian).toString(nilai);
}

// ───────────────────────────────────────────────────────
//  Helper: refresh style setelah ubah objectName
// ───────────────────────────────────────────────────────
static void segarkanGaya(QWidget *w) {
    w->style()->unpolish(w);
    w->style()->polish(w);
    w->update();
}

// ───────────────────────────────────────────────────────
//  Konstruktor
// ───────────────────────────────────────────────────────
HalamanPemesanan::HalamanPemesanan(QWidget *parent)
    : QWidget(parent), totalHarga(0), hargaFilmAktif(0)
{
    // Inisialisasi status kursi: semua kosong
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            kursiSudahDibayar[i][j] = false;

    terapkanGaya();
    bangunTampilan();
}

// ───────────────────────────────────────────────────────
//  muatUlangFilm  —  sinkronkan combo dengan AppData
// ───────────────────────────────────────────────────────
void HalamanPemesanan::muatUlangFilm() {
    segarkanComboFilm();
    if (comboFilm->count() > 0)
        onFilmDipilih(0);
}

void HalamanPemesanan::segarkanComboFilm() {
    comboFilm->blockSignals(true);
    comboFilm->clear();
    for (const Film &f : AppData::instance().daftarFilm)
        comboFilm->addItem(f.judul);
    comboFilm->blockSignals(false);
}

// ───────────────────────────────────────────────────────
//  bangunTampilan
// ───────────────────────────────────────────────────────
void HalamanPemesanan::bangunTampilan() {
    setObjectName("halamanPemesanan");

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
        QLabel *subApp  = new QLabel("SISTEM INFORMASI BIOSKOP");
        subApp->setObjectName("appSub");
        kotakJudul->addWidget(namaApp);
        kotakJudul->addWidget(subApp);

        // Tampilkan username sesi aktif
        QLabel *labelSesi = new QLabel(
            "👤  " + AppData::instance().usernameSesiAktif);
        labelSesi->setObjectName("headerSesi");

        QLabel *badge = new QLabel("  NOW SHOWING  ");
        badge->setObjectName("headerBadge");

        // Tombol logout di header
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
        garisHeader->setObjectName("garisHeader");
        garisHeader->setFrameShape(QFrame::HLine);
        garisHeader->setFixedHeight(2);
        layoutAkar->addWidget(garisHeader);

        connect(tombolLogout, &QPushButton::clicked,
                this, &HalamanPemesanan::onLogout);
    }

    // ══════════════════════════════════════════
    //  KONTEN: Panel Kiri + Panel Kanan
    // ══════════════════════════════════════════
    QHBoxLayout *layoutKonten = new QHBoxLayout();
    layoutKonten->setSpacing(0);
    layoutKonten->setContentsMargins(0, 0, 0, 0);

    // ── PANEL KIRI ─────────────────────────────
    {
        QWidget *panelKiri = new QWidget();
        panelKiri->setObjectName("panelKiri");
        panelKiri->setFixedWidth(300);

        QVBoxLayout *lv = new QVBoxLayout(panelKiri);
        lv->setContentsMargins(18, 18, 18, 18);
        lv->setSpacing(12);

        // Judul seksi pilih film
        QLabel *seksi1 = new QLabel("PILIH FILM");
        seksi1->setObjectName("labelSeksi");
        lv->addWidget(seksi1);

        // ComboBox daftar film
        comboFilm = new QComboBox();
        comboFilm->setObjectName("comboFilm");
        segarkanComboFilm();
        lv->addWidget(comboFilm);

        // Kartu info film
        {
            QWidget *kartuFilm = new QWidget();
            kartuFilm->setObjectName("kartuFilm");

            QVBoxLayout *cv = new QVBoxLayout(kartuFilm);
            cv->setSpacing(0);
            cv->setContentsMargins(0, 0, 0, 0);

            // Banner berwarna (gradient sesuai film)
            labelBannerFilm = new QLabel();
            labelBannerFilm->setObjectName("bannerFilm");
            labelBannerFilm->setFixedHeight(76);

            QVBoxLayout *layoutBanner = new QVBoxLayout(labelBannerFilm);
            layoutBanner->setContentsMargins(14, 0, 14, 10);
            layoutBanner->setAlignment(Qt::AlignBottom);

            labelJudulFilm = new QLabel();
            labelJudulFilm->setObjectName("labelJudulFilm");
            layoutBanner->addWidget(labelJudulFilm);

            // Body kartu
            QWidget *bodyKartu = new QWidget();
            bodyKartu->setObjectName("bodyKartuFilm");
            QVBoxLayout *bl = new QVBoxLayout(bodyKartu);
            bl->setContentsMargins(14, 10, 14, 12);
            bl->setSpacing(6);

            labelGenreFilm = new QLabel();
            labelGenreFilm->setObjectName("labelGenreFilm");
            bl->addWidget(labelGenreFilm);

            labelHargaFilm = new QLabel();
            labelHargaFilm->setObjectName("labelHargaFilm");
            bl->addWidget(labelHargaFilm);

            QLabel *petunjuk = new QLabel("→  Pilih kursi di sisi kanan");
            petunjuk->setObjectName("petunjukFilm");
            bl->addWidget(petunjuk);

            cv->addWidget(labelBannerFilm);
            cv->addWidget(bodyKartu);
            lv->addWidget(kartuFilm);
        }

        // Judul seksi struk
        QLabel *seksi2 = new QLabel("STRUK PEMBAYARAN");
        seksi2->setObjectName("labelSeksi");
        lv->addWidget(seksi2);

        // Area struk pembayaran
        kotakStruk = new QTextEdit();
        kotakStruk->setObjectName("kotakStruk");
        kotakStruk->setReadOnly(true);
        kotakStruk->setPlaceholderText(
            "Struk akan tampil setelah pembayaran...");
        lv->addWidget(kotakStruk, 1);

        connect(comboFilm,
                QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, &HalamanPemesanan::onFilmDipilih);

        layoutKonten->addWidget(panelKiri);
    }

    // ── Pemisah vertikal ────────────────────────
    {
        QFrame *sep = new QFrame();
        sep->setObjectName("pemisahPanel");
        sep->setFrameShape(QFrame::VLine);
        layoutKonten->addWidget(sep);
    }

    // ── PANEL KANAN (kursi) ──────────────────────
    {
        QWidget *panelKanan = new QWidget();
        panelKanan->setObjectName("panelKanan");

        QVBoxLayout *rv = new QVBoxLayout(panelKanan);
        rv->setSpacing(0);
        rv->setContentsMargins(0, 0, 0, 0);

        // Area duduk
        QWidget *areaDuduk = new QWidget();
        areaDuduk->setObjectName("areaDuduk");

        QVBoxLayout *sv = new QVBoxLayout(areaDuduk);
        sv->setContentsMargins(40, 28, 40, 20);
        sv->setSpacing(0);
        sv->setAlignment(Qt::AlignHCenter | Qt::AlignTop);

        // Label layar
        QLabel *labelLayar = new QLabel("S  C  R  E  E  N");
        labelLayar->setObjectName("labelLayar");
        labelLayar->setAlignment(Qt::AlignCenter);
        labelLayar->setFixedHeight(40);
        sv->addWidget(labelLayar);

        QLabel *petunjukLayar = new QLabel("semua kursi menghadap layar");
        petunjukLayar->setObjectName("petunjukLayar");
        petunjukLayar->setAlignment(Qt::AlignCenter);
        sv->addWidget(petunjukLayar);
        sv->addSpacing(24);

        // Kotak grid kursi
        QWidget *kotakGrid = new QWidget();
        kotakGrid->setObjectName("kotakGrid");

        QVBoxLayout *gv = new QVBoxLayout(kotakGrid);
        gv->setContentsMargins(18, 16, 18, 16);
        gv->setSpacing(10);

        // Header kolom (1–5)
        {
            QHBoxLayout *hdrKolom = new QHBoxLayout();
            hdrKolom->setSpacing(0);
            hdrKolom->addSpacing(30);

            auto tambahHeaderKolom = [&](const QString &teks) {
                QLabel *lbl = new QLabel(teks);
                lbl->setObjectName("headerKolom");
                lbl->setAlignment(Qt::AlignCenter);
                lbl->setFixedWidth(52);
                hdrKolom->addWidget(lbl);
                hdrKolom->addSpacing(6);
            };

            tambahHeaderKolom("1"); tambahHeaderKolom("2");
            hdrKolom->addSpacing(16); // lorong tengah
            tambahHeaderKolom("3"); tambahHeaderKolom("4");
            tambahHeaderKolom("5");
            hdrKolom->addStretch();
            gv->addLayout(hdrKolom);
        }

        // Baris kursi A–E
        for (int i = 0; i < 5; i++) {
            QHBoxLayout *barisKursi = new QHBoxLayout();
            barisKursi->setSpacing(0);

            // Label baris (A, B, C, D, E)
            QLabel *labelBaris = new QLabel(QString(QChar('A' + i)));
            labelBaris->setObjectName("headerBaris");
            labelBaris->setAlignment(Qt::AlignCenter);
            labelBaris->setFixedSize(24, 52);
            barisKursi->addWidget(labelBaris);
            barisKursi->addSpacing(6);

            for (int j = 0; j < 5; j++) {
                // Lorong setelah kolom 2
                if (j == 2) barisKursi->addSpacing(22);

                QString labelTombol =
                    QString(QChar('A' + i)) + QString::number(j + 1);
                gridKursi[i][j] = new QPushButton(labelTombol);
                gridKursi[i][j]->setFixedSize(52, 52);
                gridKursi[i][j]->setObjectName("kursiTersedia");

                barisKursi->addWidget(gridKursi[i][j]);
                barisKursi->addSpacing(6);

                // Lambda untuk menangkap (i, j) dengan benar
                connect(gridKursi[i][j], &QPushButton::clicked,
                        [this, i, j]() { onKursiDiklik(i, j); });
            }
            barisKursi->addStretch();
            gv->addLayout(barisKursi);
        }

        sv->addWidget(kotakGrid, 0, Qt::AlignHCenter);
        sv->addSpacing(20);

        // Legenda status kursi
        {
            QHBoxLayout *legRow = new QHBoxLayout();
            legRow->setSpacing(0);
            legRow->setAlignment(Qt::AlignCenter);

            auto tambahLegenda = [&](const QString &warna,
                                     const QString &teks) {
                QLabel *kotak = new QLabel("■");
                kotak->setStyleSheet(
                    QString("color:%1;font-size:13px;"
                            "background:transparent;").arg(warna));
                QLabel *t = new QLabel(teks);
                t->setObjectName("teksLegenda");
                legRow->addWidget(kotak);
                legRow->addSpacing(5);
                legRow->addWidget(t);
                legRow->addSpacing(22);
            };

            tambahLegenda("#B0D8C0", "Tersedia");
            tambahLegenda("#F0A898", "Dipilih");
            tambahLegenda("#D0D3DC", "Terisi");
            sv->addLayout(legRow);
        }

        sv->addStretch();
        rv->addWidget(areaDuduk, 1);

        // ── BAR SUMMARY BAWAH ─────────────────────
        {
            QFrame *garisAtas = new QFrame();
            garisAtas->setObjectName("garisAtas");
            garisAtas->setFrameShape(QFrame::HLine);
            garisAtas->setFixedHeight(1);
            rv->addWidget(garisAtas);

            QWidget *barSummary = new QWidget();
            barSummary->setObjectName("barSummary");
            barSummary->setFixedHeight(68);

            QHBoxLayout *bl = new QHBoxLayout(barSummary);
            bl->setContentsMargins(28, 0, 24, 0);
            bl->setSpacing(0);

            // Kolom Film
            QVBoxLayout *kolomFilm = new QVBoxLayout();
            kolomFilm->setSpacing(2);
            QLabel *lblFilm = new QLabel("FILM");
            lblFilm->setObjectName("barLabel");
            barLabelFilm = new QLabel("–");
            barLabelFilm->setObjectName("barNilai");
            kolomFilm->addWidget(lblFilm);
            kolomFilm->addWidget(barLabelFilm);
            bl->addLayout(kolomFilm);

            // Pemisah
            auto tambahPemisahBar = [&]() {
                QFrame *d = new QFrame();
                d->setObjectName("pemisahBar");
                d->setFrameShape(QFrame::VLine);
                bl->addSpacing(20);
                bl->addWidget(d);
                bl->addSpacing(20);
            };
            tambahPemisahBar();

            // Kolom Kursi
            QVBoxLayout *kolomKursi = new QVBoxLayout();
            kolomKursi->setSpacing(2);
            QLabel *lblKursi = new QLabel("KURSI DIPILIH");
            lblKursi->setObjectName("barLabel");
            barLabelKursi = new QLabel("–");
            barLabelKursi->setObjectName("barNilai");
            kolomKursi->addWidget(lblKursi);
            kolomKursi->addWidget(barLabelKursi);
            bl->addLayout(kolomKursi);

            tambahPemisahBar();

            // Kolom Total
            QVBoxLayout *kolomTotal = new QVBoxLayout();
            kolomTotal->setSpacing(2);
            QLabel *lblTotal = new QLabel("TOTAL");
            lblTotal->setObjectName("barLabel");
            barLabelTotal = new QLabel("Rp 0");
            barLabelTotal->setObjectName("barTotal");
            kolomTotal->addWidget(lblTotal);
            kolomTotal->addWidget(barLabelTotal);
            bl->addLayout(kolomTotal);

            bl->addStretch();

            // Tombol Reset
            tombolReset = new QPushButton("Reset");
            tombolReset->setObjectName("tombolReset");
            tombolReset->setFixedHeight(40);
            tombolReset->setMinimumWidth(90);
            bl->addWidget(tombolReset);

            bl->addSpacing(10);

            // Tombol Bayar
            tombolBayar = new QPushButton("Bayar Tiket  →");
            tombolBayar->setObjectName("tombolBayar");
            tombolBayar->setFixedHeight(40);
            tombolBayar->setMinimumWidth(150);
            bl->addWidget(tombolBayar);

            rv->addWidget(barSummary);
        }

        connect(tombolBayar, &QPushButton::clicked,
                this, &HalamanPemesanan::onBayar);
        connect(tombolReset, &QPushButton::clicked,
                this, &HalamanPemesanan::onReset);

        layoutKonten->addWidget(panelKanan, 1);
    }

    layoutAkar->addLayout(layoutKonten, 1);

    // Inisialisasi tampilan awal
    if (comboFilm->count() > 0)
        onFilmDipilih(0);
}

// ───────────────────────────────────────────────────────
//  aturStatusKursi  —  ubah objectName lalu refresh style
// ───────────────────────────────────────────────────────
void HalamanPemesanan::aturStatusKursi(int baris, int kolom,
                                        const char *namaObjek)
{
    gridKursi[baris][kolom]->setObjectName(namaObjek);
    segarkanGaya(gridKursi[baris][kolom]);
}

// ───────────────────────────────────────────────────────
//  perbaruiKartuFilm  —  sinkronkan info kartu film
// ───────────────────────────────────────────────────────
void HalamanPemesanan::perbaruiKartuFilm(int index)
{
    const Film &f = AppData::instance().daftarFilm[index];

    labelBannerFilm->setStyleSheet(
        QString("background: %1; border-radius: 11px 11px 0 0;")
            .arg(f.warnaBanner));

    labelJudulFilm->setText(f.judul);
    labelGenreFilm->setText(f.genre);
    labelHargaFilm->setText(formatRupiah(f.hargaTiket) + "  / kursi");
}

// ───────────────────────────────────────────────────────
//  perbaruiBarSummary
// ───────────────────────────────────────────────────────
void HalamanPemesanan::perbaruiBarSummary()
{
    int idx = comboFilm->currentIndex();
    if (idx < 0 || idx >= AppData::instance().daftarFilm.size()) return;

    barLabelFilm->setText(AppData::instance().daftarFilm[idx].judul);

    if (kursiDipilih.isEmpty()) {
        barLabelKursi->setText("–");
        barLabelTotal->setText("Rp 0");
    } else {
        barLabelKursi->setText(
            kursiDipilih.join("  ") +
            QString("  (%1 kursi)").arg(kursiDipilih.size()));
        barLabelTotal->setText(formatRupiah(totalHarga));
    }
}

// ───────────────────────────────────────────────────────
//  SLOT: onFilmDipilih
// ───────────────────────────────────────────────────────
void HalamanPemesanan::onFilmDipilih(int index)
{
    if (index < 0 || index >= AppData::instance().daftarFilm.size())
        return;
    hargaFilmAktif = AppData::instance().daftarFilm[index].hargaTiket;
    perbaruiKartuFilm(index);
    onReset();
}

// ───────────────────────────────────────────────────────
//  SLOT: onReset
// ───────────────────────────────────────────────────────
void HalamanPemesanan::onReset()
{
    totalHarga = 0;
    kursiDipilih.clear();
    kotakStruk->clear();

    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++) {
            kursiSudahDibayar[i][j] = false;
            aturStatusKursi(i, j, "kursiTersedia");
        }

    perbaruiBarSummary();
}

// ───────────────────────────────────────────────────────
//  SLOT: onKursiDiklik
// ───────────────────────────────────────────────────────
void HalamanPemesanan::onKursiDiklik(int baris, int kolom)
{
    // Kursi yang sudah dibayar tidak bisa diklik lagi
    if (kursiSudahDibayar[baris][kolom]) return;

    QString labelKursi =
        QString(QChar('A' + baris)) + QString::number(kolom + 1);

    if (gridKursi[baris][kolom]->objectName() == "kursiTersedia") {
        // Pilih kursi
        aturStatusKursi(baris, kolom, "kursiDipilih");
        kursiDipilih.append(labelKursi);
        totalHarga += hargaFilmAktif;
    } else {
        // Batal pilih
        aturStatusKursi(baris, kolom, "kursiTersedia");
        kursiDipilih.removeAll(labelKursi);
        totalHarga -= hargaFilmAktif;
    }

    perbaruiBarSummary();
}

// ───────────────────────────────────────────────────────
//  SLOT: onBayar
// ───────────────────────────────────────────────────────
void HalamanPemesanan::onBayar()
{
    if (totalHarga == 0) {
        kotakStruk->setText("  Silakan pilih kursi terlebih dahulu.");
        return;
    }

    int     idx       = comboFilm->currentIndex();
    QString namaFilm  = AppData::instance().daftarFilm[idx].judul;
    QString waktu     = QDateTime::currentDateTime()
                            .toString("dd-MM-yyyy   hh:mm:ss");
    int     jumlahKursi = kursiDipilih.size();

    // ── Format struk ──────────────────────────
    const QString garis44 = QString(44, '=');
    const QString dash44  = QString(44, '-');

    QString isiStruk;
    isiStruk += garis44 + "\n";
    isiStruk += "        A B S O L U T E   C I N E M A\n";
    isiStruk += "          STRUK PEMESANAN TIKET\n";
    isiStruk += garis44 + "\n\n";
    isiStruk += "  Tanggal      :  " + waktu + "\n";
    isiStruk += dash44  + "\n";
    isiStruk += "  Film         :  " + namaFilm + "\n";
    isiStruk += "  Kursi        :  " + kursiDipilih.join(", ") + "\n";
    isiStruk += dash44  + "\n";
    isiStruk += "  Harga/kursi  :  " + formatRupiah(hargaFilmAktif) + "\n";
    isiStruk += "  Jumlah       :  " + QString::number(jumlahKursi) + " kursi\n";
    isiStruk += garis44 + "\n";
    isiStruk += "  TOTAL BAYAR  :  " + formatRupiah(totalHarga) + "\n";
    isiStruk += garis44 + "\n\n";
    isiStruk += "    Terima kasih telah memilih kami!\n";
    isiStruk += "       Selamat menikmati filmnya!\n";
    isiStruk += garis44;

    kotakStruk->setText(isiStruk);

    // ── Simpan transaksi ke AppData ───────────
    Transaksi t(
        AppData::instance().idTransaksiBerikutnya++,
        namaFilm,
        kursiDipilih.join(", "),
        jumlahKursi,
        totalHarga,
        QDateTime::currentDateTime().toString("dd-MM-yyyy hh:mm:ss")
    );
    AppData::instance().tambahTransaksi(t);

    // ── Tandai kursi terisi ───────────────────
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (gridKursi[i][j]->objectName() == "kursiDipilih") {
                kursiSudahDibayar[i][j] = true;
                aturStatusKursi(i, j, "kursiTerisi");
            }

    // Reset pilihan (kursi terisi tetap terkunci)
    kursiDipilih.clear();
    totalHarga = 0;
    perbaruiBarSummary();
}

// ───────────────────────────────────────────────────────
//  SLOT: onLogout
// ───────────────────────────────────────────────────────
void HalamanPemesanan::onLogout()
{
    onReset(); // bersihkan state sebelum logout
    emit permintaanLogout();
}

// ───────────────────────────────────────────────────────
//  terapkanGaya  —  QSS stylesheet halaman pemesanan
// ───────────────────────────────────────────────────────
void HalamanPemesanan::terapkanGaya()
{
    setStyleSheet(R"(
/* ── Base ──────────────────────────────── */
QWidget {
    background-color: #F5F6F8;
    color: #1E2532;
    font-family: "Segoe UI", "Helvetica Neue", Arial;
    font-size: 13px;
}

/* ── Header ────────────────────────────── */
QWidget#appHeader { background-color: #1E2532; }
QLabel#headerIkon {
    font-size: 22px; color: #7EC8A0; background: transparent;
    min-width: 28px;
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
QLabel#headerBadge {
    font-size: 9px; font-weight: 700; letter-spacing: 2.5px;
    background-color: #3A7A58; color: #E8F5EE;
    border-radius: 14px; padding: 5px 16px;
}
QFrame#garisHeader { background-color: #3A7A58; border: none; }

/* ── Tombol logout di header ────────────── */
QPushButton#tombolLogoutHeader {
    background-color: rgba(255,255,255,0.1);
    color: #E8EDF5; border: 1px solid rgba(255,255,255,0.2);
    border-radius: 8px; font-size: 11px; font-weight: 600;
    padding: 0 12px;
}
QPushButton#tombolLogoutHeader:hover {
    background-color: rgba(255,255,255,0.18);
}

/* ── Panel ──────────────────────────────── */
QWidget#panelKiri  { background-color: #ECEEF2; }
QWidget#panelKanan { background-color: #F5F6F8; }
QWidget#areaDuduk  { background-color: #F5F6F8; }
QFrame#pemisahPanel { background-color: #D8DBE4; border: none; max-width: 1px; }

/* ── Seksi label ────────────────────────── */
QLabel#labelSeksi {
    font-size: 9px; font-weight: 700; color: #9298A8;
    letter-spacing: 2px; background: transparent;
}

/* ── ComboBox ───────────────────────────── */
QComboBox#comboFilm {
    background-color: #F5F6F8; color: #1E2532;
    border: 1px solid #C8CCD8; border-radius: 9px;
    padding: 8px 12px; font-size: 13px; font-weight: 600;
}
QComboBox#comboFilm:hover {
    border-color: #3A7A58; background-color: #EFF5F1;
}
QComboBox#comboFilm::drop-down { border: none; width: 20px; }
QComboBox#comboFilm::down-arrow {
    width: 0; height: 0;
    border-left: 4px solid transparent;
    border-right: 4px solid transparent;
    border-top: 5px solid #9298A8;
}
QComboBox#comboFilm QAbstractItemView {
    background-color: #F5F6F8; color: #1E2532;
    border: 1px solid #C8CCD8; border-radius: 8px;
    outline: none; padding: 4px;
    selection-background-color: #E8F5EE;
    selection-color: #2A5C3E;
}

/* ── Kartu film ─────────────────────────── */
QWidget#kartuFilm {
    background-color: #F5F6F8;
    border: 1px solid #D0D3DC; border-radius: 12px;
}
QLabel#bannerFilm  { border-radius: 11px 11px 0 0; }
QLabel#labelJudulFilm {
    font-size: 15px; font-weight: 700;
    color: #FFFFFF; background: transparent;
}
QWidget#bodyKartuFilm {
    background-color: #F5F6F8;
    border-radius: 0 0 11px 11px;
}
QLabel#labelGenreFilm {
    font-size: 10px; font-weight: 600; color: #7A8090;
    background: transparent; letter-spacing: 0.5px;
}
QLabel#labelHargaFilm {
    font-size: 14px; font-weight: 700;
    color: #3A7A58; background: transparent;
}
QLabel#petunjukFilm {
    font-size: 10px; color: #B0B4C0; background: transparent;
}

/* ── Struk ──────────────────────────────── */
QTextEdit#kotakStruk {
    background-color: #FAFBFC; color: #4A5060;
    border: 1px solid #D0D3DC; border-radius: 10px;
    font-family: "Courier New", monospace;
    font-size: 10px; padding: 10px;
}
QTextEdit#kotakStruk:focus { border-color: #3A7A58; }

/* ── Scrollbar ──────────────────────────── */
QScrollBar:vertical {
    background: #ECEEF2; width: 6px; border-radius: 3px;
}
QScrollBar::handle:vertical {
    background: #C0C4D0; border-radius: 3px; min-height: 20px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }

/* ── Label layar ────────────────────────── */
QLabel#labelLayar {
    background-color: #1E2532; color: #E8EDF5;
    font-size: 11px; font-weight: 700; letter-spacing: 7px;
    border-radius: 8px; min-width: 360px;
}
QLabel#petunjukLayar {
    font-size: 10px; color: #B0B4C0; background: transparent;
}

/* ── Grid box ───────────────────────────── */
QWidget#kotakGrid {
    background-color: #ECEEF2;
    border: 1px solid #D0D3DC; border-radius: 14px;
}
QLabel#headerKolom {
    font-size: 10px; font-weight: 600;
    color: #B0B4C0; background: transparent;
}
QLabel#headerBaris {
    font-size: 11px; font-weight: 700;
    color: #9298A8; background: transparent;
}

/* ── Status kursi ───────────────────────── */
QPushButton#kursiTersedia {
    background-color: #E8F5EE; color: #2A5C3E;
    border: 1px solid #B0D8C0; border-radius: 10px;
    font-size: 10px; font-weight: 700;
}
QPushButton#kursiTersedia:hover {
    background-color: #D0EDD8; border-color: #3A7A58;
    border-width: 2px; color: #1E4A30;
}
QPushButton#kursiDipilih {
    background-color: #FFF0EC; color: #9A2E1E;
    border: 2px solid #F0A898; border-radius: 10px;
    font-size: 10px; font-weight: 700;
}
QPushButton#kursiDipilih:hover {
    background-color: #FFE4DC; border-color: #D87060;
}
QPushButton#kursiTerisi {
    background-color: #ECEEF2; color: #C0C4D0;
    border: 1px solid #D0D3DC; border-radius: 10px;
    font-size: 10px; font-weight: 700;
}

/* ── Legenda ────────────────────────────── */
QLabel#teksLegenda {
    font-size: 10px; font-weight: 600;
    color: #9298A8; background: transparent;
}

/* ── Bar summary bawah ──────────────────── */
QFrame#garisAtas {
    background-color: #D8DBE4; border: none; max-height: 1px;
}
QWidget#barSummary { background-color: #ECEEF2; }
QLabel#barLabel {
    font-size: 9px; font-weight: 700; color: #9298A8;
    letter-spacing: 1.5px; background: transparent;
}
QLabel#barNilai {
    font-size: 13px; font-weight: 600;
    color: #2A3040; background: transparent;
}
QLabel#barTotal {
    font-size: 16px; font-weight: 700;
    color: #2A5C3E; background: transparent;
}
QFrame#pemisahBar {
    background-color: #D0D3DC; border: none; max-width: 1px;
}

/* ── Tombol Reset ───────────────────────── */
QPushButton#tombolReset {
    background-color: #D4D8E2; color: #4A5268;
    border: 1px solid #BEC3D0; border-radius: 9px;
    font-size: 12px; font-weight: 600; padding: 0 18px;
}
QPushButton#tombolReset:hover {
    background-color: #C4C9D8; color: #2A3040; border-color: #A8AEBB;
}
QPushButton#tombolReset:pressed { background-color: #B4BACE; }

/* ── Tombol Bayar ───────────────────────── */
QPushButton#tombolBayar {
    background-color: #3A7A58; color: #FFFFFF;
    border: none; border-radius: 9px;
    font-size: 13px; font-weight: 700;
    padding: 0 22px; letter-spacing: 0.3px;
}
QPushButton#tombolBayar:hover  { background-color: #2E6A48; }
QPushButton#tombolBayar:pressed { background-color: #245A3C; }
    )");
}

#ifndef HALAMANPEMESANAN_H
#define HALAMANPEMESANAN_H

#include <QWidget>
#include <QVector>
#include <QStringList>
#include <QPushButton>
#include <QTextEdit>
#include <QComboBox>
#include <QLabel>

// ═══════════════════════════════════════════════════════
//  HalamanPemesanan  (Halaman User)
// ═══════════════════════════════════════════════════════
class HalamanPemesanan : public QWidget {
    Q_OBJECT

public:
    explicit HalamanPemesanan(QWidget *parent = nullptr);

    // Dipanggil setiap kali halaman ini ditampilkan ulang
    // agar daftar film selalu update
    void muatUlangFilm();

signals:
    void permintaanLogout();   // Sinyal ke MainWindow untuk kembali ke login

private slots:
    void onFilmDipilih(int index);   // Ganti film aktif
    void onKursiDiklik(int baris, int kolom);
    void onBayar();
    void onReset();
    void onLogout();

private:
    // ── State pemesanan ──────────────────────────
    QPushButton *gridKursi[5][5];    // Grid 5×5 tombol kursi
    bool         kursiSudahDibayar[5][5]; // Tandai kursi terisi
    QStringList  kursiDipilih;       // Daftar label kursi yg dipilih
    int          totalHarga;
    int          hargaFilmAktif;

    // ── Widget panel kiri ────────────────────────
    QComboBox  *comboFilm;
    QLabel     *labelBannerFilm;
    QLabel     *labelJudulFilm;
    QLabel     *labelGenreFilm;
    QLabel     *labelHargaFilm;
    QTextEdit  *kotakStruk;

    // ── Widget bar bawah ─────────────────────────
    QLabel     *barLabelFilm;
    QLabel     *barLabelKursi;
    QLabel     *barLabelTotal;
    QPushButton *tombolBayar;
    QPushButton *tombolReset;

    // ── Setup ────────────────────────────────────
    void bangunTampilan();
    void terapkanGaya();

    // ── Helper ───────────────────────────────────
    void aturStatusKursi(int baris, int kolom, const char *namaObjek);
    void perbaruiBarSummary();
    void perbaruiKartuFilm(int index);
    void segarkanComboFilm(); // Sync combo dari AppData

    // Format angka ke "Rp 45.000"
    static QString formatRupiah(int nilai);
};

#endif // HALAMANPEMESANAN_H

#ifndef APPDATA_H
#define APPDATA_H

#include "model.h"

#include <QVector>
#include <QString>
#include <QFile>
#include <QDir>
#include <QStandardPaths>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

//  AppData  —  Singleton penyimpanan data in-memory
//              dengan persistensi ke file JSON
class AppData {
public:
    // Mendapatkan instance tunggal (singleton)
    static AppData &instance() {
        static AppData inst;
        return inst;
    }

    // ── Data Film (CRUD oleh admin) ──────────────
    QVector<Film>       daftarFilm;

    // ── Data Transaksi (Read admin, Create user) ─
    QVector<Transaksi>  daftarTransaksi;

    // ── Akun Login (hardcoded, tidak disimpan ke file) ──
    QVector<AkunLogin>  daftarAkun;

    // ── Counter ID ───────────────────────────────
    int idFilmBerikutnya;
    int idTransaksiBerikutnya;

    // ── Sesi aktif ───────────────────────────────
    QString usernameSesiAktif;
    QString roleSesiAktif;

    //  tambahTransaksi  —  tambah & langsung simpan
    void tambahTransaksi(const Transaksi &t) {
        daftarTransaksi.append(t);
        simpanTransaksi(); // tulis ke file segera
    }

    //  simpanSemuaFilm  —  panggil setelah CRUD film
    void simpanSemuaFilm() {
        QJsonArray arr;
        for (const Film &f : daftarFilm) {
            QJsonObject obj;
            obj["id"]          = f.id;
            obj["judul"]       = f.judul;
            obj["genre"]       = f.genre;
            obj["warnaBanner"] = f.warnaBanner;
            obj["hargaTiket"]  = f.hargaTiket;
            arr.append(obj);
        }

        // Simpan juga counter ID agar tidak bentrok setelah restart
        QJsonObject root;
        root["idFilmBerikutnya"] = idFilmBerikutnya;
        root["film"]             = arr;

        tulisJsonKeFile(pathFileFilm(), root);
    }

    //  validasiLogin
    bool validasiLogin(const QString &username,
                       const QString &password,
                       QString &roleOut) {
        for (const AkunLogin &akun : daftarAkun) {
            if (akun.username == username &&
                akun.password == password) {
                roleOut = akun.role;
                return true;
            }
        }
        return false;
    }

    //  urutkanFilmAZ  —  Selection Sort A-Z
    void urutkanFilmAZ() {
        int n = daftarFilm.size();
        for (int i = 0; i < n - 1; ++i) {
            int minIdx = i;
            for (int j = i + 1; j < n; ++j)
                if (daftarFilm[j].judul < daftarFilm[minIdx].judul)
                    minIdx = j;
            if (minIdx != i)
                qSwap(daftarFilm[i], daftarFilm[minIdx]);
        }
    }

private:
    //  Konstruktor privat
    //  Urutan: muat akun (hardcoded) -> muat film dari
    //  file (atau pakai default jika file belum ada) ->
    //  muat transaksi dari file
    AppData() : idFilmBerikutnya(5), idTransaksiBerikutnya(1) {
        // Akun login selalu hardcoded (tidak perlu disimpan)
        daftarAkun.append({"Jastin", "62", "admin"});
        daftarAkun.append({"Alysa", "66", "admin"});
        daftarAkun.append({"Riangga", "72", "admin"});
        daftarAkun.append({"Adel", "78", "admin"});
        daftarAkun.append({"Ahenno", "98", "admin"});
        daftarAkun.append({"kikitampan",  "123",  "user"});
        daftarAkun.append({"jeki",  "jeki456",  "user"});
        daftarAkun.append({"pria",  "solo",  "user"});
        daftarAkun.append({"fufufafa",  "asam sulfat",  "user"});
        daftarAkun.append({"sawit aman?",  "aman bg",  "user"});

        // Muat film: dari file jika ada, atau pakai data default
        if (!muatFilmDariFile()) {
            muatFilmDefault();
            simpanSemuaFilm(); // buat file untuk pertama kali
        }

        // Muat transaksi: dari file jika ada
        muatTransaksiDariFile();
    }

    AppData(const AppData &) = delete;
    AppData &operator=(const AppData &) = delete;

    //  Path file penyimpanan
    static QString folderData() {
        QString path = QStandardPaths::writableLocation(
            QStandardPaths::AppDataLocation);
        QDir().mkpath(path); // buat folder jika belum ada
        return path;
    }

    static QString pathFileFilm() {
        return folderData() + "/film.json";
    }

    static QString pathFileTransaksi() {
        return folderData() + "/transaksi.json";
    }

    //  tulisJsonKeFile  —  helper tulis QJsonObject ke file
    static bool tulisJsonKeFile(const QString &path,
                                const QJsonObject &obj) {
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate))
            return false;
        file.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
        file.close();
        return true;
    }

    //  bacaJsonDariFile  —  helper baca file ke QJsonObject
    static bool bacaJsonDariFile(const QString &path,
                                 QJsonObject &outObj) {
        QFile file(path);
        if (!file.exists() || !file.open(QIODevice::ReadOnly))
            return false;
        QJsonParseError err;
        QJsonDocument doc = QJsonDocument::fromJson(
            file.readAll(), &err);
        file.close();
        if (err.error != QJsonParseError::NoError || !doc.isObject())
            return false;
        outObj = doc.object();
        return true;
    }

    //  muatFilmDariFile  —  baca film.json ke QVector
    //  Kembalikan false jika file tidak ada / rusak
    bool muatFilmDariFile() {
        QJsonObject root;
        if (!bacaJsonDariFile(pathFileFilm(), root)) return false;

        if (root.contains("idFilmBerikutnya"))
            idFilmBerikutnya = root["idFilmBerikutnya"].toInt(5);

        QJsonArray arr = root["film"].toArray();
        if (arr.isEmpty()) return false;

        daftarFilm.clear();
        for (const QJsonValue &val : arr) {
            QJsonObject obj = val.toObject();
            daftarFilm.append(Film(
                obj["id"].toInt(),
                obj["judul"].toString(),
                obj["genre"].toString(),
                obj["warnaBanner"].toString(),
                obj["hargaTiket"].toInt()
                ));
        }
        urutkanFilmAZ();
        return true;
    }

    //  muatFilmDefault  —  data awal jika belum ada file
    void muatFilmDefault() {
        idFilmBerikutnya = 5;
        daftarFilm.clear();
        daftarFilm.append(Film(1, "Alice Viral 7 Menit",
                               "Thriller · Drama",
                               "qlineargradient(x1:0,y1:0,x2:1,y2:1,"
                               "stop:0 #4A2840,stop:1 #7A3A60)", 45000));
        daftarFilm.append(Film(2, "Legenda Pesut Ambalambu",
                               "Adventure · Fantasy",
                               "qlineargradient(x1:0,y1:0,x2:1,y2:1,"
                               "stop:0 #1E3A4A,stop:1 #2E6A8A)", 40000));
        daftarFilm.append(Film(3, "Si Imut Hilang Arah",
                               "Comedy · Family",
                               "qlineargradient(x1:0,y1:0,x2:1,y2:1,"
                               "stop:0 #4A3820,stop:1 #8A6030)", 50000));
        daftarFilm.append(Film(4, "Ambatukam",
                               "Drama · Comedy",
                               "qlineargradient(x1:0,y1:0,x2:1,y2:1,"
                               "stop:0 #1E3A2E,stop:1 #2E6A48)", 35000));
        urutkanFilmAZ();
    }

    //  simpanTransaksi  —  tulis transaksi.json
    void simpanTransaksi() {
        QJsonArray arr;
        for (const Transaksi &t : daftarTransaksi) {
            QJsonObject obj;
            obj["idTransaksi"]  = t.idTransaksi;
            obj["namaFilm"]     = t.namaFilm;
            obj["daftarKursi"]  = t.daftarKursi;
            obj["jumlahKursi"]  = t.jumlahKursi;
            obj["totalBayar"]   = t.totalBayar;
            obj["waktu"]        = t.waktu;
            arr.append(obj);
        }

        QJsonObject root;
        root["idTransaksiBerikutnya"] = idTransaksiBerikutnya;
        root["transaksi"]             = arr;

        tulisJsonKeFile(pathFileTransaksi(), root);
    }

    //  muatTransaksiDariFile  —  baca transaksi.json
    void muatTransaksiDariFile() {
        QJsonObject root;
        if (!bacaJsonDariFile(pathFileTransaksi(), root)) return;

        if (root.contains("idTransaksiBerikutnya"))
            idTransaksiBerikutnya =
                root["idTransaksiBerikutnya"].toInt(1);

        QJsonArray arr = root["transaksi"].toArray();
        daftarTransaksi.clear();
        for (const QJsonValue &val : arr) {
            QJsonObject obj = val.toObject();
            daftarTransaksi.append(Transaksi(
                obj["idTransaksi"].toInt(),
                obj["namaFilm"].toString(),
                obj["daftarKursi"].toString(),
                obj["jumlahKursi"].toInt(),
                obj["totalBayar"].toInt(),
                obj["waktu"].toString()
                ));
        }
    }
};

#endif // APPDATA_H
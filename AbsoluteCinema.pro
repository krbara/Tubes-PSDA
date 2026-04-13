QT       += core gui widgets
# QJsonDocument dan QStandardPaths sudah termasuk di modul core

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

TARGET   = AbsoluteCinema
TEMPLATE = app

# ── Source files ──────────────────────────────
SOURCES += \
    main.cpp           \
    mainwindow.cpp     \
    halamanlogin.cpp   \
    halamanpemesanan.cpp \
    halamanadmin.cpp

# ── Header files ──────────────────────────────
HEADERS += \
    model.h            \
    appdata.h          \
    mainwindow.h       \
    halamanlogin.h     \
    halamanpemesanan.h \
    halamanadmin.h

# ── Hapus peringatan API lama ──────────────────
DEFINES += QT_DEPRECATED_WARNINGS
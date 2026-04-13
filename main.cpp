#include <QApplication>
#include <QFont>
#include "mainwindow.h"

// ═══════════════════════════════════════════════════════
//  main  —  Entry point aplikasi Absolute Cinema
//
//  Alur:
//    1. Buat QApplication
//    2. Buat MainWindow (berisi 3 halaman via QStackedWidget)
//    3. Tampilkan jendela → loop event Qt
// ═══════════════════════════════════════════════════════
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("Absolute Cinema");
    app.setOrganizationName("Kelompok C++");
    app.setApplicationVersion("2.0");

    // Font default seluruh aplikasi
    QFont fontDefault("Segoe UI", 10);
    app.setFont(fontDefault);

    MainWindow jendela;
    jendela.show();

    return app.exec();
}

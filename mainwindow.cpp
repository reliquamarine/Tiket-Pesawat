#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "loginwindow.h"
#include <QMessageBox>
#include <QStringListModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QRandomGenerator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , flightGraph(new Graph())
    , cityCompleter(nullptr)
    , currentUserId(-1)
{
    ui->setupUi(this);

    // Initialize the graph with cities and routes
    flightGraph->initializeGraph();

    // Connect to database
    db = QSqlDatabase::addDatabase("QSQLITE", "main_connection");
    db.setDatabaseName("airplane_booking.db");
    if (!db.open()) {
        QMessageBox::warning(this, "Database Error", "Cannot connect to database!");
    }

    // Set up the UI
    initializeUI();

    // Qt auto-connect handles on_* slots automatically
}

MainWindow::~MainWindow()
{
    delete ui;
    delete flightGraph;
    delete cityCompleter;
    if (db.isOpen()) {
        db.close();
    }
}

void MainWindow::setUserId(int id)
{
    currentUserId = id;
}

void MainWindow::setUsername(const QString &username)
{
    currentUsername = username;
    // Update welcome label
    ui->welcomeLabel->setText("Selamat datang, " + currentUsername + "!");
}

void MainWindow::initializeUI()
{
    // Set window title and size
    setWindowTitle("Sistem Pemesanan Tiket Pesawat");
    resize(800, 600);

    // Set up city completer for line edits
    QStringList cityList;
    for (const QString &city : flightGraph->getAllCities()) {
        cityList << city;
    }

    cityCompleter = new QCompleter(cityList, this);
    cityCompleter->setCaseSensitivity(Qt::CaseInsensitive);
    cityCompleter->setFilterMode(Qt::MatchContains);

    ui->originCombo->setEditable(true);
    ui->originCombo->setCompleter(cityCompleter);
    ui->originCombo->addItems(cityList);

    ui->destinationCombo->setEditable(true);
    ui->destinationCombo->setCompleter(cityCompleter);
    ui->destinationCombo->addItems(cityList);

    // Set default values
    ui->originCombo->setCurrentIndex(-1);
    ui->destinationCombo->setCurrentIndex(-1);

    // Set up the result text edit
    ui->resultText->setReadOnly(true);

    // Update the city list display
    updateCityList();
}

void MainWindow::updateCityList()
{
    QStringList cities = flightGraph->getAllCities();
    QString cityList = "Daftar Kota Tersedia:\n";

    // Group cities by region for better readability
    QMap<QString, QStringList> regions;

    // Define regions (simplified grouping)
    QStringList sumatra = {"Banda Aceh", "Medan", "Pekanbaru", "Padang", "Jambi",
                           "Palembang", "Bengkulu", "Bandar Lampung", "Pangkal Pinang", "Tanjung Pinang"};

    QStringList java = {"Jakarta", "Bandung", "Semarang", "Yogyakarta", "Surabaya",
                        "Bogor", "Malang", "Surakarta", "Tangerang", "Depok", "Bekasi", "Banten"};

    QStringList kalimantan = {"Pontianak", "Palangkaraya", "Banjarmasin", "Samarinda",
                              "Balikpapan", "Tanjung Selor", "Tanjung Redeb", "Nanga Bulik", "Pangkalan Bun"};

    QStringList sulawesi = {"Manado", "Gorontalo", "Palu", "Makassar", "Kendari",
                            "Mamuju", "Bitung", "Parepare", "Palopo", "Bau-Bau", "Kotamobagu"};

    QStringList baliNusa = {"Denpasar", "Mataram", "Kupang", "Bima", "Labuan Bajo",
                            "Ende", "Ruteng", "Waingapu", "Atambua", "Maumere"};

    QStringList malukuPapua = {"Ambon", "Ternate", "Tidore", "Sofifi", "Manokwari",
                               "Jayapura", "Merauke", "Biak", "Sorong", "Timika"};

    // Add cities to regions
    for (const QString &city : cities) {
        if (sumatra.contains(city)) regions["Sumatra"] << city;
        else if (java.contains(city)) regions["Jawa"] << city;
        else if (kalimantan.contains(city)) regions["Kalimantan"] << city;
        else if (sulawesi.contains(city)) regions["Sulawesi"] << city;
        else if (baliNusa.contains(city)) regions["Bali & Nusa Tenggara"] << city;
        else if (malukuPapua.contains(city)) regions["Maluku & Papua"] << city;
        else regions["Lainnya"] << city;
    }

    // Format the city list by regions
    for (auto it = regions.constBegin(); it != regions.constEnd(); ++it) {
        if (!it.value().isEmpty()) {
            cityList += "\n" + it.key() + ":\n";
            cityList += "  " + it.value().join(", ") + "\n";
        }
    }

    ui->citiesText->setPlainText(cityList);
}

QString MainWindow::formatCurrency(int amount) const
{
    return "Rp " + QLocale(QLocale::Indonesian).toString(amount) + ",-";
}

void MainWindow::on_searchButton_clicked()
{
    QString origin = ui->originCombo->currentText().trimmed();
    QString destination = ui->destinationCombo->currentText().trimmed();

    // Validate input
    if (origin.isEmpty() || destination.isEmpty()) {
        QMessageBox::warning(this, "Input Tidak Valid", "Silakan pilih kota asal dan tujuan.");
        return;
    }

    if (origin == destination) {
        QMessageBox::information(this, "Informasi", "Kota asal dan tujuan tidak boleh sama.");
        return;
    }

    // Find the shortest path
    int totalCost = 0;
    QVector<QString> path = flightGraph->findShortestPath(origin, destination, totalCost);

    // Display results
    if (path.isEmpty() || totalCost < 0) {
        ui->resultText->setPlainText(
            "Tidak ditemukan rute dari " + origin + " ke " + destination + ".\n"
                                                                           "Silakan coba rute lain."
            );

        // Disable the book button if no route is found
        ui->bookButton->setEnabled(false);
    } else {
        QString result = "Rute terpendek dari " + origin + " ke " + destination + ":\n\n";
        result += "Biaya total: " + formatCurrency(totalCost * 1000) + "\n\n";
        result += "Rute yang ditempuh:\n";

        // Display the path
        for (int i = 0; i < path.size(); ++i) {
            result += path[i];
            if (i < path.size() - 1) {
                result += " → ";
            }
        }

        // Add some sample flight details
        result += "\n\nDetail Penerbangan:\n";
        for (int i = 0; i < path.size() - 1; ++i) {
            // In a real app, you would look up the actual flight cost between these cities
            result += QString("%1 → %2: %3\n").arg(path[i], path[i+1], formatCurrency(500000 + (QRandomGenerator::global()->bounded(2000000))));
        }

        ui->resultText->setPlainText(result);
    }
}

void MainWindow::on_clearButton_clicked()
{
    ui->originCombo->setCurrentIndex(-1);
    ui->destinationCombo->setCurrentIndex(-1);
    ui->resultText->clear();
}

void MainWindow::on_bookButton_clicked()
{
    QString origin = ui->originCombo->currentText().trimmed();
    QString destination = ui->destinationCombo->currentText().trimmed();

    if (origin.isEmpty() || destination.isEmpty()) {
        QMessageBox::warning(this, "Error", "Silakan pilih kota asal dan tujuan terlebih dahulu!");
        return;
    }

    if (origin == destination) {
        QMessageBox::warning(this, "Error", "Kota asal dan tujuan tidak boleh sama!");
        return;
    }

    // Find the shortest path
    int totalCost = 0;
    QVector<QString> path = flightGraph->findShortestPath(origin, destination, totalCost);

    if (path.isEmpty() || totalCost < 0) {
        QMessageBox::warning(this, "Error", "Tidak ada rute yang tersedia untuk rute ini!");
        return;
    }

    // Confirm booking
    QString route = path.join(" → ");
    QString message = QString("Apakah Anda yakin ingin memesan tiket?\n\n"
                              "Rute: %1\n"
                              "Biaya: %2")
                          .arg(route)
                          .arg(formatCurrency(totalCost * 1000));

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Konfirmasi Pemesanan", message,
                                                              QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (saveBooking(origin, destination, totalCost, route)) {
            QMessageBox::information(this, "Sukses", "Pemesanan berhasil! Silakan lihat riwayat pemesanan Anda.");
            ui->resultText->append("\n\n✓ PEMESANAN BERHASIL!");
        } else {
            QMessageBox::critical(this, "Error", "Gagal menyimpan pemesanan. Silakan coba lagi.");
        }
    }
}

void MainWindow::on_logoutButton_clicked()
{
    QMessageBox::StandardButton reply = QMessageBox::question(this, "Logout", "Apakah Anda yakin ingin logout?",
                                                              QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // Close current window and exit application
        // This will return to the original login window from main.cpp
        this->close();
    }
}

void MainWindow::on_viewBookingsButton_clicked()
{
    displayUserBookings();
}

bool MainWindow::saveBooking(const QString &origin, const QString &destination, int totalCost, const QString &route)
{
    if (currentUserId == -1) {
        return false;
    }

    QSqlQuery query(db);
    query.prepare("INSERT INTO bookings (user_id, origin, destination, total_cost, route) "
                  "VALUES (?, ?, ?, ?, ?)");
    query.addBindValue(currentUserId);
    query.addBindValue(origin);
    query.addBindValue(destination);
    query.addBindValue(totalCost);
    query.addBindValue(route);

    return query.exec();
}

void MainWindow::displayUserBookings()
{
    if (currentUserId == -1) {
        QMessageBox::warning(this, "Error", "User tidak valid!");
        return;
    }

    QSqlQuery query(db);
    query.prepare("SELECT origin, destination, total_cost, route, booking_date "
                  "FROM bookings WHERE user_id = ? ORDER BY booking_date DESC");
    query.addBindValue(currentUserId);

    if (query.exec()) {
        QString bookingsText = "RIWAYAT PEMESANAN ANDA:\n";
        bookingsText += QString("=").repeated(50) + "\n\n";

        bool hasBookings = false;
        while (query.next()) {
            hasBookings = true;
            QString origin = query.value(0).toString();
            QString destination = query.value(1).toString();
            int totalCost = query.value(2).toInt();
            QString route = query.value(3).toString();
            QString bookingDate = query.value(4).toString();

            bookingsText += QString("Tanggal: %1\n").arg(bookingDate);
            bookingsText += QString("Rute: %1\n").arg(route);
            bookingsText += QString("Biaya: %1\n").arg(formatCurrency(totalCost * 1000));
            bookingsText += QString("-").repeated(30) + "\n";
        }

        if (!hasBookings) {
            bookingsText += "Belum ada pemesanan yang dilakukan.";
        }

        // Create dialog to show bookings
        QDialog *bookingsDialog = new QDialog(this);
        bookingsDialog->setWindowTitle("Riwayat Pemesanan");
        bookingsDialog->resize(600, 400);

        QVBoxLayout *layout = new QVBoxLayout(bookingsDialog);
        QTextEdit *bookingsDisplay = new QTextEdit();
        bookingsDisplay->setReadOnly(true);
        bookingsDisplay->setPlainText(bookingsText);
        bookingsDisplay->setFont(QFont("Consolas", 10));

        QPushButton *closeButton = new QPushButton("Tutup");
        connect(closeButton, &QPushButton::clicked, bookingsDialog, &QDialog::accept);

        layout->addWidget(bookingsDisplay);
        layout->addWidget(closeButton);

        bookingsDialog->exec();
        bookingsDialog->deleteLater();
    } else {
        QMessageBox::information(this, "Info", "Gagal mengambil data pemesanan: " + query.lastError().text());
    }
}

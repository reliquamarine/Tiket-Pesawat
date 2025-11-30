#include "loginwindow.h"
#include "./ui_loginwindow.h"
#include "mainwindow.h"
#include <QMessageBox>
#include <QCryptographicHash>
#include <QSqlQuery>
#include <QSqlError>

LoginWindow::LoginWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);

    // Initialize database
    if (!initializeDatabase()) {
        QMessageBox::critical(this, "Database Error", "Failed to initialize database!");
    }

    // Set window properties
    setWindowTitle("Login - Sistem Pemesanan Tiket Pesawat");
    setFixedSize(400, 300);

    // Qt auto-connect handles on_* slots automatically
}

LoginWindow::~LoginWindow()
{
    delete ui;
    if (db.isOpen()) {
        db.close();
    }
}

bool LoginWindow::initializeDatabase()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("airplane_booking.db");

    if (!db.open()) {
        qDebug() << "Database Error: " << db.lastError().text();
        return false;
    }

    setupDatabase();
    return true;
}

void LoginWindow::setupDatabase()
{
    QSqlQuery query;

    // Create users table
    QString createUsersTable = "CREATE TABLE IF NOT EXISTS users ("
                               "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                               "username TEXT UNIQUE NOT NULL, "
                               "password TEXT NOT NULL, "
                               "email TEXT UNIQUE NOT NULL, "
                               "full_name TEXT NOT NULL, "
                               "phone TEXT, "
                               "created_at DATETIME DEFAULT CURRENT_TIMESTAMP)";

    if (!query.exec(createUsersTable)) {
        qDebug() << "Error creating users table: " << query.lastError().text();
    }

    // Create bookings table for future use
    QString createBookingsTable = "CREATE TABLE IF NOT EXISTS bookings ("
                                  "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                                  "user_id INTEGER NOT NULL, "
                                  "origin TEXT NOT NULL, "
                                  "destination TEXT NOT NULL, "
                                  "total_cost INTEGER NOT NULL, "
                                  "route TEXT NOT NULL, "
                                  "booking_date DATETIME DEFAULT CURRENT_TIMESTAMP, "
                                  "FOREIGN KEY (user_id) REFERENCES users (id))";

    if (!query.exec(createBookingsTable)) {
        qDebug() << "Error creating bookings table: " << query.lastError().text();
    }
}

void LoginWindow::on_loginButton_clicked()
{
    QString username = ui->usernameEdit->text().trimmed();
    QString password = ui->passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Login Error", "Username dan password harus diisi!");
        return;
    }

    // Hash the password
    QString hashedPassword = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();

    QSqlQuery query;
    query.prepare("SELECT id, full_name FROM users WHERE username = ? AND password = ?");
    query.addBindValue(username);
    query.addBindValue(hashedPassword);

    if (query.exec() && query.next()) {
        int userId = query.value(0).toInt();
        QString fullName = query.value(1).toString();

        QMessageBox::information(this, "Login Berhasil", "Selamat datang, " + fullName + "!");

        // Open main window and close login window
        MainWindow *mainWindow = new MainWindow();
        mainWindow->setUserId(userId);
        mainWindow->setUsername(username);
        mainWindow->show();

        // Close this login window completely
        this->close();
    } else {
        QMessageBox::warning(this, "Login Error", "Username atau password salah!");
    }
}

void LoginWindow::on_registerButton_clicked()
{
    // Create registration dialog
    QDialog *registerDialog = new QDialog(this);
    registerDialog->setWindowTitle("Registrasi Pengguna Baru");
    registerDialog->setFixedSize(350, 400);

    QVBoxLayout *layout = new QVBoxLayout(registerDialog);

    // Form fields
    QLineEdit *usernameEdit = new QLineEdit();
    QLineEdit *passwordEdit = new QLineEdit();
    passwordEdit->setEchoMode(QLineEdit::Password);
    QLineEdit *confirmPasswordEdit = new QLineEdit();
    confirmPasswordEdit->setEchoMode(QLineEdit::Password);
    QLineEdit *emailEdit = new QLineEdit();
    QLineEdit *fullNameEdit = new QLineEdit();
    QLineEdit *phoneEdit = new QLineEdit();

    // Set stylesheet for all QLineEdit fields
    QString lineEditStyle = "QLineEdit { "
                           "background-color: white; "
                           "color: #2c3e50; "
                           "border: 1px solid #bdc3c7; "
                           "border-radius: 4px; "
                           "padding: 8px; "
                           "font-size: 12px; "
                           "}";
    
    usernameEdit->setStyleSheet(lineEditStyle);
    passwordEdit->setStyleSheet(lineEditStyle);
    confirmPasswordEdit->setStyleSheet(lineEditStyle);
    emailEdit->setStyleSheet(lineEditStyle);
    fullNameEdit->setStyleSheet(lineEditStyle);
    phoneEdit->setStyleSheet(lineEditStyle);

    // Labels
    layout->addWidget(new QLabel("Username:"));
    layout->addWidget(usernameEdit);
    layout->addWidget(new QLabel("Password:"));
    layout->addWidget(passwordEdit);
    layout->addWidget(new QLabel("Konfirmasi Password:"));
    layout->addWidget(confirmPasswordEdit);
    layout->addWidget(new QLabel("Email:"));
    layout->addWidget(emailEdit);
    layout->addWidget(new QLabel("Nama Lengkap:"));
    layout->addWidget(fullNameEdit);
    layout->addWidget(new QLabel("No. Telepon (opsional):"));
    layout->addWidget(phoneEdit);

    // Buttons
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *registerBtn = new QPushButton("Daftar");
    QPushButton *cancelBtn = new QPushButton("Batal");

    buttonLayout->addWidget(registerBtn);
    buttonLayout->addWidget(cancelBtn);
    layout->addLayout(buttonLayout);

    // Connect buttons
    connect(registerBtn, &QPushButton::clicked, [=]() {
        QString username = usernameEdit->text().trimmed();
        QString password = passwordEdit->text();
        QString confirmPassword = confirmPasswordEdit->text();
        QString email = emailEdit->text().trimmed();
        QString fullName = fullNameEdit->text().trimmed();
        QString phone = phoneEdit->text().trimmed();

        // Validation
        if (username.isEmpty() || password.isEmpty() || confirmPassword.isEmpty() ||
            email.isEmpty() || fullName.isEmpty()) {
            QMessageBox::warning(registerDialog, "Error", "Semua field kecuali telepon harus diisi!");
            return;
        }

        if (password != confirmPassword) {
            QMessageBox::warning(registerDialog, "Error", "Password tidak cocok!");
            return;
        }

        if (password.length() < 6) {
            QMessageBox::warning(registerDialog, "Error", "Password minimal 6 karakter!");
            return;
        }

        // Hash password
        QString hashedPassword = QCryptographicHash::hash(password.toUtf8(), QCryptographicHash::Sha256).toHex();

        // Insert into database
        QSqlQuery query;
        query.prepare("INSERT INTO users (username, password, email, full_name, phone) "
                      "VALUES (?, ?, ?, ?, ?)");
        query.addBindValue(username);
        query.addBindValue(hashedPassword);
        query.addBindValue(email);
        query.addBindValue(fullName);
        query.addBindValue(phone);

        if (query.exec()) {
            QMessageBox::information(registerDialog, "Sukses", "Registrasi berhasil! Silakan login.");
            registerDialog->accept();
        } else {
            QMessageBox::warning(registerDialog, "Error", "Registrasi gagal: " + query.lastError().text());
        }
    });

    connect(cancelBtn, &QPushButton::clicked, registerDialog, &QDialog::reject);

    // Show dialog
    if (registerDialog->exec() == QDialog::Accepted) {
        // Clear login fields for convenience
        ui->usernameEdit->clear();
        ui->passwordEdit->clear();
        ui->usernameEdit->setFocus();
    }

    registerDialog->deleteLater();
}

void LoginWindow::on_loginSuccess(const QString &username)
{
    // This slot can be used for additional login success handling
    Q_UNUSED(username)
}

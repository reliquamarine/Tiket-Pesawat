#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QCompleter>
#include <QSqlDatabase>
#include "graph.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void setUserId(int id);
    void setUsername(const QString &username);

private slots:
    void on_searchButton_clicked();
    void on_clearButton_clicked();
    void on_bookButton_clicked();
    void on_logoutButton_clicked();
    void on_viewBookingsButton_clicked();

private:
    Ui::MainWindow *ui;
    Graph *flightGraph;
    QCompleter *cityCompleter;
    QSqlDatabase db;
    int currentUserId;
    QString currentUsername;

    void initializeUI();
    void updateCityList();
    QString formatCurrency(int amount) const;
    bool saveBooking(const QString &origin, const QString &destination, int totalCost, const QString &route);
    void displayUserBookings();
};

#endif // MAINWINDOW_H

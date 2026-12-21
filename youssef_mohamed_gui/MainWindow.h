// ============================================================
// Social Network V3 - Person 5: GUI
// File: MainWindow.h - window declaration.
// ============================================================

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QString>
#include "Graph.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Qt connects these automatically to the buttons with the same name (btnAddUser, ...)
    void on_btnAddUser_clicked();
    void on_btnAddFriendship_clicked();
    void on_btnRemoveUser_clicked();
    void on_btnRemoveFriendship_clicked();
    void on_btnViewUsers_clicked();
    void on_btnSuggest_clicked();

private:
    Ui::MainWindow *ui;
    Graph graph;          // the whole social network
    QString fileName;     // where we save the data

    void showUsers();
    void saveData();
    int getId(QLineEdit *box, QString what);
    QString getMessage(int result);
};

#endif

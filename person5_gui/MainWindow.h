// ============================================================
// Social Network V3 - Person 5: GUI
// File: MainWindow.h - main window declaration.
// ============================================================

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>

#include "Graph.h"

class QLineEdit;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onAddUser();
    void onAddFriendship();
    void onRemoveUser();
    void onRemoveFriendship();
    void onViewUsers();
    void onSuggest();

private:
    Ui::MainWindow *ui;
    Graph graph;
    QString dataFile;

    void refreshUsers();
    void saveData();
    bool readId(QLineEdit *edit, const QString &fieldName, int &id);
    static QString describe(GraphResult result);
};

#endif // MAINWINDOW_H

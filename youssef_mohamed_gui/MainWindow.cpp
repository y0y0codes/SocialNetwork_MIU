// ============================================================
// Social Network V3 - Person 5: GUI
// File: MainWindow.cpp - button handlers, lists, messages.
// ============================================================

#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QCoreApplication>
#include <QIntValidator>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    dataFile = QCoreApplication::applicationDirPath() + "/socialnetwork.txt";

    // Only positive integers are accepted in the ID fields
    QIntValidator *validator = new QIntValidator(1, 999999999, this);
    ui->lineEditUserId->setValidator(validator);
    ui->lineEditFriend1->setValidator(validator);
    ui->lineEditFriend2->setValidator(validator);
    ui->lineEditSuggestId->setValidator(validator);
    ui->lineEditRemoveUserId->setValidator(validator);
    ui->lineEditUnfriend1->setValidator(validator);
    ui->lineEditUnfriend2->setValidator(validator);

    connect(ui->btnAddUser, &QPushButton::clicked, this, &MainWindow::onAddUser);
    connect(ui->btnAddFriendship, &QPushButton::clicked, this, &MainWindow::onAddFriendship);
    connect(ui->btnRemoveUser, &QPushButton::clicked, this, &MainWindow::onRemoveUser);
    connect(ui->btnRemoveFriendship, &QPushButton::clicked, this, &MainWindow::onRemoveFriendship);
    connect(ui->btnViewUsers, &QPushButton::clicked, this, &MainWindow::onViewUsers);
    connect(ui->btnSuggest, &QPushButton::clicked, this, &MainWindow::onSuggest);

    // Load previously saved data
    if (graph.loadFromFile(dataFile.toStdString()))
        statusBar()->showMessage(
            QString("Loaded %1 user(s) from file.").arg(graph.getUserCount()), 5000);
    else
        statusBar()->showMessage("No saved data found. Starting with an empty network.", 5000);

    refreshUsers();
}

MainWindow::~MainWindow()
{
    delete ui;
}

QString MainWindow::describe(GraphResult result)
{
    switch (result) {
    case GraphResult::Ok:             return "Done.";
    case GraphResult::InvalidInput:   return "Invalid input. The ID must be positive and the name must not be empty or contain '|'.";
    case GraphResult::DuplicateId:    return "A user with this ID already exists.";
    case GraphResult::NetworkFull:    return QString("The network is full (maximum %1 users).").arg(MAX_USERS);
    case GraphResult::UserNotFound:   return "One or both user IDs do not exist.";
    case GraphResult::SameUser:       return "A user cannot be friends with themselves.";
    case GraphResult::AlreadyFriends: return "These users are already friends.";
    case GraphResult::NotFriends:     return "These users are not friends.";
    }
    return QString();
}

bool MainWindow::readId(QLineEdit *edit, const QString &fieldName, int &id)
{
    bool ok = false;
    id = edit->text().trimmed().toInt(&ok);
    if (!ok || id <= 0) {
        QMessageBox::warning(this, "Invalid ID",
                             QString("Please enter a valid positive number for: %1").arg(fieldName));
        edit->setFocus();
        return false;
    }
    return true;
}

void MainWindow::saveData()
{
    if (!graph.saveToFile(dataFile.toStdString()))
        QMessageBox::warning(this, "Save failed", "Could not save data to:\n" + dataFile);
}

void MainWindow::refreshUsers()
{
    ui->listUsers->clear();

    for (int i = 0; i < graph.getUserCount(); i++) {
        const User &u = graph.getUserAt(i);

        QString friends;
        for (int j = 0; j < graph.getUserCount(); j++) {
            if (graph.areFriends(i, j)) {
                if (!friends.isEmpty())
                    friends += ", ";
                friends += QString::fromStdString(graph.getUserAt(j).getName());
            }
        }
        if (friends.isEmpty())
            friends = "none";

        ui->listUsers->addItem(QString("ID %1  |  %2  |  Friends: %3")
                                   .arg(u.getId())
                                   .arg(QString::fromStdString(u.getName()))
                                   .arg(friends));
    }
}

void MainWindow::onAddUser()
{
    int id;
    if (!readId(ui->lineEditUserId, "User ID", id))
        return;

    QString name = ui->lineEditUserName->text().trimmed();
    GraphResult result = graph.addUser(id, name.toStdString());

    if (result != GraphResult::Ok) {
        QMessageBox::warning(this, "Add User", describe(result));
        return;
    }

    saveData();
    refreshUsers();
    statusBar()->showMessage(QString("User '%1' (ID %2) added.").arg(name).arg(id), 5000);
    ui->lineEditUserId->clear();
    ui->lineEditUserName->clear();
    ui->lineEditUserId->setFocus();
}

void MainWindow::onAddFriendship()
{
    int id1, id2;
    if (!readId(ui->lineEditFriend1, "First user ID", id1))
        return;
    if (!readId(ui->lineEditFriend2, "Second user ID", id2))
        return;

    GraphResult result = graph.addFriendship(id1, id2);
    if (result != GraphResult::Ok) {
        QMessageBox::warning(this, "Add Friendship", describe(result));
        return;
    }

    saveData();
    refreshUsers();
    statusBar()->showMessage(QString("Users %1 and %2 are now friends.").arg(id1).arg(id2), 5000);
    ui->lineEditFriend1->clear();
    ui->lineEditFriend2->clear();
    ui->lineEditFriend1->setFocus();
}

void MainWindow::onRemoveUser()
{
    int id;
    if (!readId(ui->lineEditRemoveUserId, "User ID", id))
        return;

    int index = graph.findIndex(id);
    if (index == -1) {
        QMessageBox::warning(this, "Remove User", "No user with this ID exists.");
        return;
    }

    QString name = QString::fromStdString(graph.getUserAt(index).getName());
    QMessageBox::StandardButton answer = QMessageBox::question(
        this, "Remove User",
        QString("Remove '%1' (ID %2) and all of their friendships?").arg(name).arg(id));
    if (answer != QMessageBox::Yes)
        return;

    GraphResult result = graph.removeUser(id);
    if (result != GraphResult::Ok) {
        QMessageBox::warning(this, "Remove User", describe(result));
        return;
    }

    saveData();
    refreshUsers();
    ui->listSuggestions->clear();   // old suggestions may no longer be valid
    statusBar()->showMessage(QString("User '%1' (ID %2) removed.").arg(name).arg(id), 5000);
    ui->lineEditRemoveUserId->clear();
    ui->lineEditRemoveUserId->setFocus();
}

void MainWindow::onRemoveFriendship()
{
    int id1, id2;
    if (!readId(ui->lineEditUnfriend1, "First user ID", id1))
        return;
    if (!readId(ui->lineEditUnfriend2, "Second user ID", id2))
        return;

    GraphResult result = graph.removeFriendship(id1, id2);
    if (result != GraphResult::Ok) {
        QMessageBox::warning(this, "Remove Friendship", describe(result));
        return;
    }

    saveData();
    refreshUsers();
    ui->listSuggestions->clear();   // old suggestions may no longer be valid
    statusBar()->showMessage(QString("Users %1 and %2 are no longer friends.").arg(id1).arg(id2), 5000);
    ui->lineEditUnfriend1->clear();
    ui->lineEditUnfriend2->clear();
    ui->lineEditUnfriend1->setFocus();
}

void MainWindow::onViewUsers()
{
    refreshUsers();
    statusBar()->showMessage(QString("%1 user(s) registered.").arg(graph.getUserCount()), 5000);
}

void MainWindow::onSuggest()
{
    int id;
    if (!readId(ui->lineEditSuggestId, "User ID", id))
        return;

    int idx[MAX_USERS];
    int mutual[MAX_USERS];
    int count = graph.suggestFriends(id, idx, mutual, MAX_USERS);

    ui->listSuggestions->clear();

    if (count < 0) {
        QMessageBox::warning(this, "Friend Suggestions", "No user with this ID exists.");
        return;
    }

    if (count == 0) {
        ui->listSuggestions->addItem("No suggestions available for this user.");
        statusBar()->showMessage("No friend suggestions found.", 5000);
        return;
    }

    for (int i = 0; i < count; i++) {
        const User &u = graph.getUserAt(idx[i]);
        ui->listSuggestions->addItem(
            QString("%1.  %2 (ID %3)  -  %4 mutual friend(s)")
                .arg(i + 1)
                .arg(QString::fromStdString(u.getName()))
                .arg(u.getId())
                .arg(mutual[i]));
    }
    statusBar()->showMessage(QString("%1 suggestion(s) found for user %2.").arg(count).arg(id), 5000);
}

// ============================================================
// Social Network V3 - Person 5: GUI
// File: MainWindow.cpp - buttons, lists and messages.
// ============================================================

#include "MainWindow.h"
#include "ui_MainWindow.h"

#include <QCoreApplication>
#include <QMessageBox>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // the file is saved in the same folder as the exe
    fileName = QCoreApplication::applicationDirPath() + "/socialnetwork.txt";

    // load the old data if there is a file
    if (graph.loadFromFile(fileName.toStdString())) {
        statusBar()->showMessage("Data loaded from the file", 5000);
    } else {
        statusBar()->showMessage("No saved file found, starting with an empty network", 5000);
    }

    showUsers();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// turns the result code from the Graph into a message
QString MainWindow::getMessage(int result)
{
    switch (result) {
    case RES_OK:
        return "Done.";
    case RES_INVALID_INPUT:
        return "Invalid input. The ID must be positive and the name must not be empty or contain '|'.";
    case RES_DUPLICATE_ID:
        return "A user with this ID already exists.";
    case RES_NETWORK_FULL:
        return QString("The network is full (maximum %1 users).").arg(MAX_USERS);
    case RES_USER_NOT_FOUND:
        return "One or both user IDs do not exist.";
    case RES_SAME_USER:
        return "A user cannot be friends with themselves.";
    case RES_ALREADY_FRIENDS:
        return "These users are already friends.";
    case RES_NOT_FRIENDS:
        return "These users are not friends.";
    }
    return "Unknown error.";
}

// reads a number from a text box, returns -1 if it is not a valid id
int MainWindow::getId(QLineEdit *box, QString what)
{
    bool ok;
    int id = box->text().trimmed().toInt(&ok);
    if (!ok || id <= 0) {
        QMessageBox::warning(this, "Invalid ID", "Please enter a valid number (bigger than 0) for: " + what);
        box->setFocus();
        return -1;
    }
    return id;
}

// saves everything to the file, we call this after every change
void MainWindow::saveData()
{
    if (!graph.saveToFile(fileName.toStdString())) {
        QMessageBox::warning(this, "Save failed", "Could not save the data to: " + fileName);
    }
}

// fills the users list with every user and his friends
void MainWindow::showUsers()
{
    ui->listUsers->clear();

    for (int i = 0; i < graph.getUserCount(); i++) {
        User u = graph.getUserAt(i);

        // collect the names of the friends of this user
        QString friends = "";
        for (int j = 0; j < graph.getUserCount(); j++) {
            if (graph.areFriends(i, j)) {
                if (friends != "") {
                    friends = friends + ", ";
                }
                friends = friends + QString::fromStdString(graph.getUserAt(j).getName());
            }
        }
        if (friends == "") {
            friends = "none";
        }

        ui->listUsers->addItem(QString("ID %1  |  %2  |  Friends: %3")
                                   .arg(u.getId())
                                   .arg(QString::fromStdString(u.getName()))
                                   .arg(friends));
    }
}

void MainWindow::on_btnAddUser_clicked()
{
    int id = getId(ui->lineEditUserId, "User ID");
    if (id == -1) {
        return;
    }

    QString name = ui->lineEditUserName->text().trimmed();

    int result = graph.addUser(id, name.toStdString());
    if (result != RES_OK) {
        QMessageBox::warning(this, "Add User", getMessage(result));
        return;
    }

    saveData();
    showUsers();
    statusBar()->showMessage("User added", 5000);
    ui->lineEditUserId->clear();
    ui->lineEditUserName->clear();
}

void MainWindow::on_btnAddFriendship_clicked()
{
    int id1 = getId(ui->lineEditFriend1, "First user ID");
    if (id1 == -1) {
        return;
    }
    int id2 = getId(ui->lineEditFriend2, "Second user ID");
    if (id2 == -1) {
        return;
    }

    int result = graph.addFriendship(id1, id2);
    if (result != RES_OK) {
        QMessageBox::warning(this, "Add Friendship", getMessage(result));
        return;
    }

    saveData();
    showUsers();
    statusBar()->showMessage("Friendship added", 5000);
    ui->lineEditFriend1->clear();
    ui->lineEditFriend2->clear();
}

void MainWindow::on_btnRemoveUser_clicked()
{
    int id = getId(ui->lineEditRemoveUserId, "User ID");
    if (id == -1) {
        return;
    }

    // check that the user exists
    int index = graph.findIndex(id);
    if (index == -1) {
        QMessageBox::warning(this, "Remove User", "No user with this ID exists.");
        return;
    }

    // ask the user to confirm because removing a user also removes his friendships
    QString name = QString::fromStdString(graph.getUserAt(index).getName());
    QMessageBox::StandardButton answer = QMessageBox::question(this, "Remove User",
        QString("Remove '%1' (ID %2) and all of his friendships?").arg(name).arg(id));
    if (answer != QMessageBox::Yes) {
        return;
    }

    int result = graph.removeUser(id);
    if (result != RES_OK) {
        QMessageBox::warning(this, "Remove User", getMessage(result));
        return;
    }

    saveData();
    showUsers();
    ui->listSuggestions->clear();   // the old suggestions can be wrong now
    statusBar()->showMessage("User removed", 5000);
    ui->lineEditRemoveUserId->clear();
}

void MainWindow::on_btnRemoveFriendship_clicked()
{
    int id1 = getId(ui->lineEditUnfriend1, "First user ID");
    if (id1 == -1) {
        return;
    }
    int id2 = getId(ui->lineEditUnfriend2, "Second user ID");
    if (id2 == -1) {
        return;
    }

    int result = graph.removeFriendship(id1, id2);
    if (result != RES_OK) {
        QMessageBox::warning(this, "Remove Friendship", getMessage(result));
        return;
    }

    saveData();
    showUsers();
    ui->listSuggestions->clear();   // the old suggestions can be wrong now
    statusBar()->showMessage("Friendship removed", 5000);
    ui->lineEditUnfriend1->clear();
    ui->lineEditUnfriend2->clear();
}

void MainWindow::on_btnViewUsers_clicked()
{
    showUsers();
    statusBar()->showMessage(QString("%1 user(s) registered").arg(graph.getUserCount()), 5000);
}

void MainWindow::on_btnSuggest_clicked()
{
    int id = getId(ui->lineEditSuggestId, "User ID");
    if (id == -1) {
        return;
    }

    int resultIndex[MAX_USERS];
    int resultMutual[MAX_USERS];
    int count = graph.suggestFriends(id, resultIndex, resultMutual);

    ui->listSuggestions->clear();

    if (count == -1) {
        QMessageBox::warning(this, "Friend Suggestions", "No user with this ID exists.");
        return;
    }

    if (count == 0) {
        ui->listSuggestions->addItem("No suggestions available for this user.");
        return;
    }

    // the Graph already sorted them, so we just show them in order
    for (int i = 0; i < count; i++) {
        User u = graph.getUserAt(resultIndex[i]);
        ui->listSuggestions->addItem(QString("%1.  %2 (ID %3)  -  %4 mutual friend(s)")
                                         .arg(i + 1)
                                         .arg(QString::fromStdString(u.getName()))
                                         .arg(u.getId())
                                         .arg(resultMutual[i]));
    }
    statusBar()->showMessage(QString("%1 suggestion(s) found").arg(count), 5000);
}

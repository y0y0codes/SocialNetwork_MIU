// ============================================================
// Social Network V3 - Person 4: File handling
// File: GraphFile.cpp - saveToFile and loadFromFile.
// ============================================================

#include "Graph.h"
#include <fstream>
#include <sstream>
#include <cstdlib>

// file format:
// USERS 3
// 1|Ali
// 2|Sara
// 3|Omar
// FRIENDSHIPS 2
// 1 2
// 2 3
bool Graph::saveToFile(string filename) {
    ofstream file(filename.c_str());
    if (!file) {
        return false;
    }

    file << "USERS " << userCount << endl;
    for (int i = 0; i < userCount; i++) {
        file << users[i].getId() << "|" << users[i].getName() << endl;
    }

    // count the friendships first (j starts from i + 1 so we count each one only once)
    int friendships = 0;
    for (int i = 0; i < userCount; i++) {
        for (int j = i + 1; j < userCount; j++) {
            if (matrix[i][j]) {
                friendships++;
            }
        }
    }

    file << "FRIENDSHIPS " << friendships << endl;
    for (int i = 0; i < userCount; i++) {
        for (int j = i + 1; j < userCount; j++) {
            if (matrix[i][j]) {
                file << users[i].getId() << " " << users[j].getId() << endl;
            }
        }
    }

    file.close();
    return true;
}

bool Graph::loadFromFile(string filename) {
    ifstream file(filename.c_str());
    if (!file) {
        return false;   // there is no file yet (first time we run the program)
    }

    clear();

    string line;
    string word;
    int n = 0;
    int m = 0;

    // first line: USERS n
    if (!getline(file, line)) {
        return false;
    }
    istringstream firstLine(line);
    firstLine >> word >> n;
    if (word != "USERS") {
        return false;
    }

    // the users, every line is id|name
    for (int i = 0; i < n; i++) {
        if (!getline(file, line)) {
            break;
        }
        size_t pos = line.find('|');
        if (pos == string::npos) {
            continue;   // bad line
        }
        int id = atoi(line.substr(0, pos).c_str());
        string name = line.substr(pos + 1);
        addUser(id, name);
    }

    // FRIENDSHIPS m
    if (!getline(file, line)) {
        return true;
    }
    word = "";
    istringstream secondLine(line);
    secondLine >> word >> m;
    if (word != "FRIENDSHIPS") {
        return true;
    }

    // the friendships, every line is two ids
    for (int i = 0; i < m; i++) {
        if (!getline(file, line)) {
            break;
        }
        istringstream ss(line);
        int a, b;
        if (ss >> a >> b) {
            addFriendship(a, b);
        }
    }

    file.close();
    return true;
}

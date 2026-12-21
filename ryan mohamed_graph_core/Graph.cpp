// ============================================================
// Social Network V3 - Person 2: Graph core
// File: Graph.cpp - users and friendships (add, remove, find).
// BFS suggestions are in person3_bfs_suggestions/GraphSuggest.cpp
// and save/load are in person4_file_handling/GraphFile.cpp
// ============================================================

#include "Graph.h"

Graph::Graph() {
    clear();
}

// makes the network empty
void Graph::clear() {
    userCount = 0;
    for (int i = 0; i < MAX_USERS; i++) {
        users[i] = User();
        for (int j = 0; j < MAX_USERS; j++) {
            matrix[i][j] = false;
        }
    }
}

int Graph::findIndex(int id) {
    for (int i = 0; i < userCount; i++) {
        if (users[i].getId() == id) {
            return i;
        }
    }
    return -1;   // not found
}

int Graph::getUserCount() {
    return userCount;
}

User Graph::getUserAt(int index) {
    return users[index];
}

int Graph::addUser(int id, string name) {
    // the id must be positive and the name can not be empty
    // the name can not have | because we use it in the file
    if (id <= 0 || name == "" || name.find('|') != string::npos) {
        return RES_INVALID_INPUT;
    }
    if (findIndex(id) != -1) {
        return RES_DUPLICATE_ID;
    }
    if (userCount == MAX_USERS) {
        return RES_NETWORK_FULL;
    }

    users[userCount] = User(id, name);
    userCount++;
    return RES_OK;
}

int Graph::removeUser(int id) {
    int index = findIndex(id);
    if (index == -1) {
        return RES_USER_NOT_FOUND;
    }

    // 1) move the users after it one place to the left
    for (int i = index; i < userCount - 1; i++) {
        users[i] = users[i + 1];
    }

    // 2) move the rows of the matrix up
    for (int i = index; i < userCount - 1; i++) {
        for (int j = 0; j < userCount; j++) {
            matrix[i][j] = matrix[i + 1][j];
        }
    }

    // 3) move the columns of the matrix to the left
    for (int j = index; j < userCount - 1; j++) {
        for (int i = 0; i < userCount; i++) {
            matrix[i][j] = matrix[i][j + 1];
        }
    }

    // 4) the last row and column are not used anymore so we clear them
    // (if we forget this the old friendships come back when we add a new user)
    int last = userCount - 1;
    users[last] = User();
    for (int k = 0; k < userCount; k++) {
        matrix[last][k] = false;
        matrix[k][last] = false;
    }

    userCount--;
    return RES_OK;
}

int Graph::addFriendship(int id1, int id2) {
    if (id1 == id2) {
        return RES_SAME_USER;
    }

    int a = findIndex(id1);
    int b = findIndex(id2);
    if (a == -1 || b == -1) {
        return RES_USER_NOT_FOUND;
    }

    if (matrix[a][b] == true) {
        return RES_ALREADY_FRIENDS;
    }

    // friendship works in both directions
    matrix[a][b] = true;
    matrix[b][a] = true;
    return RES_OK;
}

int Graph::removeFriendship(int id1, int id2) {
    if (id1 == id2) {
        return RES_SAME_USER;
    }

    int a = findIndex(id1);
    int b = findIndex(id2);
    if (a == -1 || b == -1) {
        return RES_USER_NOT_FOUND;
    }

    if (matrix[a][b] == false) {
        return RES_NOT_FRIENDS;
    }

    matrix[a][b] = false;
    matrix[b][a] = false;
    return RES_OK;
}

bool Graph::areFriends(int i, int j) {
    return matrix[i][j];
}

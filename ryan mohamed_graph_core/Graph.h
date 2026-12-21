// ============================================================
// Social Network V3 - Person 2: Graph core
// File: Graph.h - Graph class declaration (used by Persons 2, 3 and 4).
// ============================================================

#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "User.h"
using namespace std;

const int MAX_USERS = 100;

// the functions return one of these so the gui can show the right message
enum GraphResult {
    RES_OK,
    RES_INVALID_INPUT,
    RES_DUPLICATE_ID,
    RES_NETWORK_FULL,
    RES_USER_NOT_FOUND,
    RES_SAME_USER,
    RES_ALREADY_FRIENDS,
    RES_NOT_FRIENDS
};

class Graph {
private:
    User users[MAX_USERS];
    bool matrix[MAX_USERS][MAX_USERS];   // matrix[i][j] is true when user i and user j are friends
    int userCount;

public:
    Graph();
    void clear();

    // users
    int addUser(int id, string name);
    int removeUser(int id);
    int findIndex(int id);      // position of the user in the array, -1 if not found
    int getUserCount();
    User getUserAt(int index);

    // friendships
    int addFriendship(int id1, int id2);
    int removeFriendship(int id1, int id2);
    bool areFriends(int i, int j);   // i and j are positions, not ids

    // friend suggestions with BFS
    int countMutual(int a, int b);
    int suggestFriends(int userId, int resultIndex[], int resultMutual[]);

    // files
    bool saveToFile(string filename);
    bool loadFromFile(string filename);
};

#endif

// ============================================================
// Social Network V3 - Person 2: Graph core
// File: Graph.h - Graph class declaration (shared by Persons 2, 3 and 4).
// ============================================================

#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include "User.h"

const int MAX_USERS = 100;

enum class GraphResult {
    Ok,
    InvalidInput,
    DuplicateId,
    NetworkFull,
    UserNotFound,
    SameUser,
    AlreadyFriends,
    NotFriends
};

// Social network represented as an undirected graph using an adjacency matrix.
class Graph {
private:
    User users[MAX_USERS];
    bool adj[MAX_USERS][MAX_USERS];
    int  userCount;

    int countMutual(int a, int b) const;

public:
    Graph();

    void clear();

    // Users
    GraphResult addUser(int id, const std::string& name);
    int  findIndex(int id) const;            // -1 if not found
    GraphResult removeUser(int id);          // also removes all of the user's friendships
    int  getUserCount() const;
    const User& getUserAt(int index) const;

    // Friendships
    GraphResult addFriendship(int id1, int id2);
    GraphResult removeFriendship(int id1, int id2);
    bool areFriends(int indexA, int indexB) const;
    int  friendCount(int index) const;

    // BFS friend suggestions (exactly two connections away), ranked by
    // number of mutual friends (highest first).
    // Fills outIdx[] with user indexes and outMutual[] with mutual counts.
    // Returns the number of suggestions, or -1 if userId does not exist.
    int suggestFriends(int userId, int outIdx[], int outMutual[], int maxOut) const;

    // File handling
    bool saveToFile(const std::string& path) const;
    bool loadFromFile(const std::string& path);
};

#endif // GRAPH_H

// ============================================================
// Social Network V3 - Person 2: Graph core
// File: Graph.cpp - users, friendships, add/remove, lookups.
// (BFS suggestions are in person3_bfs_suggestions/GraphSuggest.cpp,
//  save/load are in person4_file_handling/GraphFile.cpp.)
// ============================================================

#include "Graph.h"


static std::string trim(const std::string& s) {
    size_t start = 0;
    size_t end = s.size();
    while (start < end && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n'))
        start++;
    while (end > start && (s[end - 1] == ' ' || s[end - 1] == '\t' || s[end - 1] == '\r' || s[end - 1] == '\n'))
        end--;
    return s.substr(start, end - start);
}

Graph::Graph() {
    clear();
}

void Graph::clear() {
    userCount = 0;
    for (int i = 0; i < MAX_USERS; i++) {
        users[i] = User();
        for (int j = 0; j < MAX_USERS; j++)
            adj[i][j] = false;
    }
}

GraphResult Graph::addUser(int id, const std::string& name) {
    std::string cleanName = trim(name);
    if (id <= 0 || cleanName.empty() ||
        cleanName.find('|') != std::string::npos ||
        cleanName.find('\n') != std::string::npos)
        return GraphResult::InvalidInput;

    if (findIndex(id) != -1)
        return GraphResult::DuplicateId;

    if (userCount >= MAX_USERS)
        return GraphResult::NetworkFull;

    users[userCount] = User(id, cleanName);
    userCount++;
    return GraphResult::Ok;
}

int Graph::findIndex(int id) const {
    for (int i = 0; i < userCount; i++)
        if (users[i].getId() == id)
            return i;
    return -1;
}

int Graph::getUserCount() const {
    return userCount;
}

const User& Graph::getUserAt(int index) const {
    return users[index];
}

GraphResult Graph::addFriendship(int id1, int id2) {
    if (id1 == id2)
        return GraphResult::SameUser;

    int a = findIndex(id1);
    int b = findIndex(id2);
    if (a == -1 || b == -1)
        return GraphResult::UserNotFound;

    if (adj[a][b])
        return GraphResult::AlreadyFriends;

    adj[a][b] = true;
    adj[b][a] = true;   // undirected
    return GraphResult::Ok;
}

GraphResult Graph::removeFriendship(int id1, int id2) {
    if (id1 == id2)
        return GraphResult::SameUser;

    int a = findIndex(id1);
    int b = findIndex(id2);
    if (a == -1 || b == -1)
        return GraphResult::UserNotFound;

    if (!adj[a][b])
        return GraphResult::NotFriends;

    adj[a][b] = false;
    adj[b][a] = false;   // keep the matrix symmetric
    return GraphResult::Ok;
}

GraphResult Graph::removeUser(int id) {
    int idx = findIndex(id);
    if (idx == -1)
        return GraphResult::UserNotFound;

    // 1) Shift the users after idx one position to the left.
    for (int i = idx; i < userCount - 1; i++)
        users[i] = users[i + 1];

    // 2) Shift the matrix rows up (this overwrites the removed user's row).
    for (int i = idx; i < userCount - 1; i++)
        for (int j = 0; j < userCount; j++)
            adj[i][j] = adj[i + 1][j];

    // 3) Shift the matrix columns left (this overwrites the removed user's column).
    for (int j = idx; j < userCount - 1; j++)
        for (int i = 0; i < userCount; i++)
            adj[i][j] = adj[i][j + 1];

    // 4) Clear the last (now unused) slot, row and column.
    int last = userCount - 1;
    users[last] = User();
    for (int k = 0; k < userCount; k++) {
        adj[last][k] = false;
        adj[k][last] = false;
    }

    userCount--;
    return GraphResult::Ok;
}

bool Graph::areFriends(int indexA, int indexB) const {
    return adj[indexA][indexB];
}

int Graph::friendCount(int index) const {
    int c = 0;
    for (int j = 0; j < userCount; j++)
        if (adj[index][j])
            c++;
    return c;
}

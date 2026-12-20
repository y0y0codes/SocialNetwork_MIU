// ============================================================
// Social Network V3 - Person 4: File handling
// File: GraphFile.cpp - Graph::saveToFile and Graph::loadFromFile.
// ============================================================

#include "Graph.h"

#include <fstream>
#include <sstream>
#include <cstdlib>

bool Graph::saveToFile(const std::string& path) const {
    std::ofstream out(path.c_str());
    if (!out)
        return false;

    out << "USERS " << userCount << "\n";
    for (int i = 0; i < userCount; i++)
        out << users[i].getId() << "|" << users[i].getName() << "\n";

    int edges = 0;
    for (int i = 0; i < userCount; i++)
        for (int j = i + 1; j < userCount; j++)
            if (adj[i][j])
                edges++;

    out << "FRIENDSHIPS " << edges << "\n";
    for (int i = 0; i < userCount; i++)
        for (int j = i + 1; j < userCount; j++)
            if (adj[i][j])
                out << users[i].getId() << " " << users[j].getId() << "\n";

    return out.good();
}

bool Graph::loadFromFile(const std::string& path) {
    std::ifstream in(path.c_str());
    if (!in)
        return false;   // no saved file yet

    clear();

    std::string line, tag;
    int n = 0, m = 0;

    if (!std::getline(in, line))
        return false;
    {
        std::istringstream ss(line);
        ss >> tag >> n;
        if (tag != "USERS")
            return false;
    }

    for (int i = 0; i < n; i++) {
        if (!std::getline(in, line))
            return false;
        size_t p = line.find('|');
        if (p == std::string::npos)
            continue;
        int id = std::atoi(line.substr(0, p).c_str());
        addUser(id, line.substr(p + 1));
    }

    if (!std::getline(in, line))
        return true;    // users only, no friendships section
    {
        std::istringstream ss(line);
        tag.clear();
        ss >> tag >> m;
        if (tag != "FRIENDSHIPS")
            return true;
    }

    for (int i = 0; i < m; i++) {
        if (!std::getline(in, line))
            break;
        std::istringstream ss(line);
        int a, b;
        if (ss >> a >> b)
            addFriendship(a, b);
    }

    return true;
}

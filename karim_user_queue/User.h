// ============================================================
// Social Network V3 - Person 1: User class + circular Queue
// File: User.h - the User class (id + name).
// ============================================================

#ifndef USER_H
#define USER_H

#include <string>
using namespace std;

// one user of the social network
class User {
private:
    int id;
    string name;

public:
    // default constructor (needed because Graph has an array of users)
    User() {
        id = 0;
        name = "";
    }

    User(int newId, string newName) {
        id = newId;
        name = newName;
    }

    int getId() {
        return id;
    }

    string getName() {
        return name;
    }
};

#endif

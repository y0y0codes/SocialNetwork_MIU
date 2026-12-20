// ============================================================
// Social Network V3 - Person 1: User class + circular Queue
// File: User.h - the User class (id + name).
// ============================================================

#ifndef USER_H
#define USER_H

#include <string>

// A user in the social network (C++ class, not a struct).
class User {
private:
    int id;
    std::string name;

public:
    User() : id(0), name("") {}
    User(int userId, const std::string& userName) : id(userId), name(userName) {}

    int getId() const { return id; }
    const std::string& getName() const { return name; }

    void setId(int userId) { id = userId; }
    void setName(const std::string& userName) { name = userName; }
};

#endif // USER_H

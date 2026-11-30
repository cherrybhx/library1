#ifndef LIBRARY_H
#define LIBRARY_H

#include <iostream>
#include <vector>
#include <string>
#include "Resource.h"
#include "User.h"
using namespace std;

class Library
{
private:
    vector<Resource*> resList;
    vector<User*> userList;

public:
    Library() = default;
    ~Library();

    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    void addResource(Resource* r);
    bool delResource(const string& id);
    Resource* findResById(const string& id) const;
    void showAllResource() const;
    bool isResIdExist(const string& id) const;//是否重复

    void addUser(User* u);
    User* findUserById(const string& uid) const;
    bool isUserIdExist(const string& uid) const;
    bool delUser(const string& uid);
    void showAllUsers() const;

    bool saveResources(const string& filename);
    bool loadResources(const string& filename);
};
#endif

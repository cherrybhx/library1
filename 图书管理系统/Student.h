#ifndef STUDENT_H
#define STUDENT_H
#include "User.h"
using namespace std;

class Student : public User
{
public:
    Student(string sid = "", string name = "", string dep = "", int maxBor = 5);
    ~Student() override = default;

    void showUserInfo() const override;
};
#endif

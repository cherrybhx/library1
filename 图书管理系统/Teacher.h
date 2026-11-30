#ifndef TEACHER_H
#define TEACHER_H
#include "User.h"
using namespace std;

class Teacher : public User
{
public:
    Teacher(string tid = "", string name = "", string dep = "", int maxBor = 10);
    ~Teacher() override = default;

    void showUserInfo() const override;
};
#endif

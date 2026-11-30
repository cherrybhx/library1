#include "Student.h"
using namespace std;

Student::Student(string sid, string name_, string dep_, int maxBor)
    : User(sid, name_, dep_, maxBor)
{
}

void Student::showUserInfo() const
{
    cout << "学生  学号:" << uid
        << "  姓名:" << name
        << "  院系:" << department
        << "  可借:" << maxBorrow << " 本" << endl;
}

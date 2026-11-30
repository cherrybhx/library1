#include "Teacher.h"
using namespace std;

Teacher::Teacher(string tid, string name_, string dep_, int maxBor)
    : User(tid, name_, dep_, maxBor)
{
}

void Teacher::showUserInfo() const
{
    cout << "教师  工号:" << uid
        << "  姓名:" << name
        << "  院系:" << department
        << "  可借:" << maxBorrow << " 本" << endl;
}

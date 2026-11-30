#ifndef USER_H
#define USER_H
#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include "Resource.h"
using namespace std;

// 借阅规则：免费借 30 天，逾期每天罚 1 元
const int BORROW_DAYS = 30;
const int FINE_PER_DAY = 1;

// 一条借阅记录 = 资源指针 + 借书时间
struct BorrowRecord
{
    Resource* res;        // 只持有指针，不拥有资源
    time_t borrowTime;    // 借书时间戳（秒）
};

string formatDate(time_t t);   // 把时间戳格式化成 YYYY-MM-DD

class User
{
protected:
    string uid;     // 学号/工号，创建后不可修改
    string name;
    string department;
    int maxBorrow;       // 最大借阅数
    vector<BorrowRecord> borrowList; // 只持有指针，不拥有资源

public:
    User(string uid = "", string name = "", string dep = "", int maxBor = 3);
    virtual ~User() = default;

    bool borrowBook(Resource* res);
    bool returnBook(const string& resId);
    void showBorrowed() const;

    string getUid() const;
    string getName() const;
    string getDepartment() const;
    int getBorrowCnt() const;
    int getMaxBorrow() const;
    const vector<BorrowRecord>& getBorrowList() const;

    void setUserInfo(const string& name_, const string& dep_, int maxBor_);

    // 由 Library 在馆藏变动时调用，保证借阅列表与资源生命周期同步
    void addBorrowedResource(Resource* r, time_t t = 0);
    void removeBorrowedResource(Resource* r);
    void clearBorrowed();

    virtual void showUserInfo() const = 0;
};
#endif

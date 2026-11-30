#include "User.h"
#include <chrono>
#include <format>
using namespace std;

string formatDate(time_t t)
{
    return format("{:%Y-%m-%d}",
        chrono::zoned_time(chrono::current_zone(), chrono::system_clock::from_time_t(t)));
}

User::User(string uid_, string name_, string dep_, int maxBor)
    : uid(uid_), name(name_), department(dep_), maxBorrow(maxBor > 0 ? maxBor : 1)
{
}

bool User::borrowBook(Resource* res)
{
    if (!res)
    {
        cout << "借阅失败：资源不存在" << endl;
        return false;
    }
    if (borrowList.size() >= maxBorrow)
    {
        cout << "借阅失败：已达到最大借阅数 " << maxBorrow << endl;
        return false;
    }
    if (!res->getCanBorrow())
    {
        cout << "借阅失败：该资源不可借" << endl;
        return false;
    }
    for (auto& rec : borrowList)
        if (rec.res == res)
        {
            cout << "借阅失败：你已经借过该资源" << endl;
            return false;
        }

    res->setCount(res->getCount() - 1);
    borrowList.push_back({ res, time(nullptr) });   // 记录借书时刻
    cout << "借阅成功：" << res->getName() << "  借书日期：" << formatDate(time(nullptr)) << endl;
    return true;
}

bool User::returnBook(const string& resId)
{
    for (auto it = borrowList.begin(); it != borrowList.end(); ++it)
    {
        if (it->res->getId() == resId)
        {
            it->res->setCount(it->res->getCount() + 1);
            cout << "归还成功：" << it->res->getName() << endl;

            // 用 chrono 直接算出借书到现在经过了多少天
            auto days = chrono::duration_cast<chrono::days>(
                chrono::system_clock::now() - chrono::system_clock::from_time_t(it->borrowTime)).count();
            if (days > BORROW_DAYS)
            {
                int late = int(days - BORROW_DAYS);
                cout << "逾期 " << late << " 天，罚款 " << late * FINE_PER_DAY << " 元" << endl;
            }
            else
            {
                cout << "未逾期，无罚款" << endl;
            }
            borrowList.erase(it);
            return true;
        }
    }
    cout << "归还失败：未借到该资源" << endl;
    return false;
}

void User::showBorrowed() const
{
    cout << "==== " << name << "(" << uid << ") 的借阅列表 ====" << endl;
    if (borrowList.empty())
    {
        cout << "暂无借阅记录" << endl;
        return;
    }
    for (const auto& rec : borrowList)
    {
        rec.res->show();
        cout << "  借书日期：" << formatDate(rec.borrowTime) << endl;
    }
}

string User::getUid() const { return uid; }
string User::getName() const { return name; }
string User::getDepartment() const { return department; }
int User::getBorrowCnt() const { return int(borrowList.size()); }
int User::getMaxBorrow() const { return maxBorrow; }
const vector<BorrowRecord>& User::getBorrowList() const { return borrowList; }

void User::setUserInfo(const string& name_, const string& dep_, int maxBor_)
{
    name = name_;
    department = dep_;
    maxBorrow = maxBor_ > 0 ? maxBor_ : 1;
    if (borrowList.size() > maxBorrow)
    {
        cout << "提示：当前借阅数已超过新的上限，归还前不可再借" << endl;
    }
}

void User::addBorrowedResource(Resource* r, time_t t)
{
    if (!r) return;
    for (const auto& rec : borrowList)
        if (rec.res == r) return;             // 已存在就不重复加
    borrowList.push_back({ r, t > 0 ? t : time(nullptr) });
}

void User::removeBorrowedResource(Resource* r)
{
    for (auto it = borrowList.begin(); it != borrowList.end(); )
    {
        if (it->res == r)
            it = borrowList.erase(it);   // 删掉后迭代器指向下一条
        else
            ++it;
    }
}

void User::clearBorrowed()
{
    borrowList.clear();
}

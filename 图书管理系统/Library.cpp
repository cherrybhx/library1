#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include "EBook.h"
#include "Student.h"
#include "Teacher.h"
#include <fstream>
using namespace std;

Library::~Library()
{
    for (auto u : userList) delete u;
    for (auto p : resList) delete p;
}

void Library::addResource(Resource* r)
{
    if (r) resList.push_back(r);
}

bool Library::delResource(const string& id)
{
    for (auto it = resList.begin(); it != resList.end(); ++it)
    {
        if ((*it)->getId() == id)
        {
            Resource* victim = *it;
            for (auto u : userList) {
                u->removeBorrowedResource(victim);
            }
            resList.erase(it);
            delete victim;
            cout << "资源删除成功" << endl;
            return true;
        }
    }
    cout << "未找到该资源" << endl;
    return false;
}

Resource* Library::findResById(const string& id) const
{
    for (auto p : resList) {
        if (p->getId() == id) {
            return p;
        }
    }
    return nullptr;
}

void Library::showAllResource() const
{
    cout << "======== 全部馆藏资源 ========" << endl;
    if (resList.empty()) { 
        cout << "馆藏为空" << endl; 
        return; 
    }
    for (auto p : resList) {
        p->show();
    }
}

void Library::addUser(User* u)
{
    if (u) userList.push_back(u);
}

User* Library::findUserById(const string& uid) const
{
    for (auto p : userList) {
        if (p->getUid() == uid) return p;
    }
       
    return nullptr;
}

bool Library::delUser(const string& uid)
{
    for (auto it = userList.begin(); it != userList.end(); ++it)
    {
        if ((*it)->getUid() == uid)
        {
            User* victim = *it;
            for (const auto& rec : victim->getBorrowList()) {
                rec.res->setCount(rec.res->getCount() + 1);
            }
            userList.erase(it);
            delete victim;
            cout << "用户删除成功" << endl;
            return true;
        }
    }
    cout << "未找到该用户" << endl;
    return false;
}

void Library::showAllUsers() const
{
    cout << "======== 全部用户 ========" << endl;
    if (userList.empty()) {
        cout << "暂无用户" << endl; 
        return; 
    }
    for (auto u : userList) {
        u->showUserInfo();
    }
}

bool Library::saveResources(const string& filename)
{
    ofstream ofs(filename);
    if (!ofs) { 
        cout << "无法打开文件" << endl; 
        return false; 
    }

    for (auto p : resList) p->saveToFile(ofs);
    for (auto u : userList)
    { if (!u) continue;   // 防止空指针解引用，跳过
        ofs << "USER " << (dynamic_cast<Student*>(u) ? "STUDENT" : "TEACHER")
            << ' ' << u->getUid() << ' ' << u->getName() << ' '
            << u->getDepartment() << ' ' << u->getMaxBorrow() << '\n';
        for (const auto& rec : u->getBorrowList())
            ofs << "BORROW " << u->getUid() << ' ' << rec.res->getId() << ' ' << rec.borrowTime << '\n';
    }
    cout << "数据已保存" << endl;
    return true;
}

bool Library::loadResources(const string& filename)
{
    ifstream ifs(filename);
    if (!ifs) {
        cout << "文件不存在或无法打开，已跳过加载" << endl; 
        return false; 
    }
    for (auto u : userList) {
        u->clearBorrowed();
    }//删除用户之前先清除借阅指针，防止野指针
    for (auto u : userList) delete u;//释放内存
    userList.clear();
    for (auto p : resList) delete p;
    resList.clear();

    string type;
    while (ifs >> type)//文件里面读取第一个单词放进type
    {
        if (type == "BOOK" || type == "MAGAZINE" || type == "EBOOK")
        {
            Resource* r = nullptr;//初始化为空
            if (type == "BOOK") {
                r = new Book();
            }
            else if (type == "MAGAZINE") {
                r = new Magazine();
            }
            else {
                r = new EBook();
            }
            if (r->readFromFile(ifs) && !isResIdExist(r->getId())) {
                resList.push_back(r);
            }
            else delete r;
        }
        else if (type == "USER")
        {
            // USER 子类型 账号 姓名 院系 上限（空格分隔，全部用 >> 读入）
            string sub, uid, name, dep;
            int maxBor;
            if (!(ifs >> sub >> uid >> name >> dep >> maxBor)) continue;
            User* u = nullptr;
            if (sub == "STUDENT") {
                u = new Student(uid, name, dep, maxBor);
            }
            else if (sub == "TEACHER") {
                u = new Teacher(uid, name, dep, maxBor);
            }
            if (u && !isUserIdExist(u->getUid())) {
                userList.push_back(u);
            }
            else delete u;
        }
        else if (type == "BORROW")
        {
            // BORROW 账号 资源编号 借书时间戳
            string uid, rid;
            long long t;
            if (!(ifs >> uid >> rid >> t)) continue;
            User* u = findUserById(uid);
            Resource* r = findResById(rid);
            if (u && r) u->addBorrowedResource(r, (time_t)t);
        }
        else
        {
            string rest;
            getline(ifs, rest);
        }
    }
    cout << "数据已加载" << endl;
    return true;
}

bool Library::isResIdExist(const string& id) const
{
    for (auto p : resList)
        if (p->getId() == id) return true;
    return false;
}

bool Library::isUserIdExist(const string& uid) const
{
    for (auto p : userList)
        if (p->getUid() == uid) return true;
    return false;
}

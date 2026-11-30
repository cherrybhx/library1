#include <iostream>
#include <limits>
#include <string>
#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include "EBook.h"
#include "Student.h"
#include "Teacher.h"
using namespace std;

// 输入失败时清理缓冲区，避免后面的读取连锁失败
bool inputOK()
{
    if (cin.fail())
    {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

bool readInt(int& x) { cin >> x; return inputOK(); }
bool readStr(string& s) { cin >> s; return inputOK(); }

void menu()
{
    cout << "\n======== 图书馆管理系统 ========" << endl;

    cout << "  ---- 馆藏管理 ----\n";
    cout << "1  添加馆藏资源\n";
    cout << "2  查看全部馆藏\n";
    cout << "3  查看馆藏详情\n";
    cout << "4  修改馆藏信息\n";
    cout << "5  删除馆藏资源\n";

    cout << "  ---- 用户管理 ----\n";
    cout << "6  添加用户\n";
    cout << "7  查看全部用户\n";
    cout << "8  查看用户详情\n";
    cout << "9  修改用户信息\n";
    cout << "10  删除用户\n";

    cout << "  ---- 借阅管理 ----\n";
    cout << "11  借书\n";
    cout << "12  还书\n";
    cout << "13  查看借阅记录\n";

    cout << "  ---- 数据管理 ----\n";
    cout << "14  保存数据\n";
    cout << "15  加载数据\n";

    cout << "0   退出系统\n";
    cout << "请选择：";
}

int main()
{
    Library lib;
    lib.loadResources("res.txt");

    int op;
    while (true)
    {
        menu();
        if (!readInt(op))
        {
            cout << "输入无效" << endl;
            continue;
        }

        if (op == 0)
        {
            lib.saveResources("res.txt");
            break;
        }
        // ---------- 馆藏管理 ----------
        else if (op == 1)
        {
            int t;
            cout << "1 普通图书  2 期刊杂志  3 电子资源，请选择：";
            if (!readInt(t)) { cout << "输入无效" << endl; continue; }
            if (t < 1 || t > 3) { cout << "无效的资源类型" << endl; continue; }

            string id, name, author, press, ext;
            int cnt;
            cout << "请输入 编号 书名 作者 出版社 馆藏数量：";
            if (!readStr(id) || !readStr(name) || !readStr(author) || !readStr(press) || !readInt(cnt))
            { cout << "输入无效" << endl; continue; }
            if (lib.isResIdExist(id)) { cout << "编号已存在" << endl; continue; }

            if (t == 1)
            {
                cout << "ISBN：";
                if (!readStr(ext)) { cout << "输入无效" << endl; continue; }
                lib.addResource(new Book(id, name, author, press, cnt, ext));//向上转型
            }
            else if (t == 2)
            {
                cout << "期号：";
                if (!readStr(ext)) { cout << "输入无效" << endl; continue; }
                lib.addResource(new Magazine(id, name, author, press, cnt, ext));
            }
            else
            {
                cout << "资源链接：";
                if (!readStr(ext)) { cout << "输入无效" << endl; continue; }
                lib.addResource(new EBook(id, name, author, press, cnt, ext));
            }
            cout << "添加资源成功" << endl;
        }
        //查看全部馆藏
        else if (op == 2)
        {
            lib.showAllResource();
        }
        //查看单个资源详情
        else if (op == 3)
        {
            string rid;
            cout << "资源编号：";
            if (!readStr(rid)) { cout << "输入无效" << endl; continue; }
            Resource* r = lib.findResById(rid);
            if (r) r->show();
            else cout << "找不到该资源" << endl;
        }
        //修改
        else if (op == 4)
        {
            string rid;
            cout << "资源编号：";
            if (!readStr(rid)) { cout << "输入无效" << endl; continue; }
            Resource* r = lib.findResById(rid);
            if (!r) { cout << "找不到该资源" << endl; continue; }
            r->show();
            string name, author, press, ext;
            int cnt;
            cout << "新的 书名 作者 出版社 馆藏数量：";
            if (!readStr(name) || !readStr(author) || !readStr(press) || !readInt(cnt))
            { cout << "输入无效" << endl; continue; }
            r->setBaseInfo(name, author, press, cnt);

			if (Book* b = dynamic_cast<Book*>(r))//转为Book类型
            {
                cout << "新ISBN：";
                if (!readStr(ext)) { cout << "输入无效" << endl; continue; }
                b->setIsbn(ext);
            }
            else if (Magazine* m = dynamic_cast<Magazine*>(r))
            {
                cout << "新期号：";
                if (!readStr(ext)) { cout << "输入无效" << endl; continue; }
                m->setIssue(ext);
            }
            else if (EBook* e = dynamic_cast<EBook*>(r))
            {
                cout << "新链接：";
                if (!readStr(ext)) { cout << "输入无效" << endl; continue; }
                e->setUrl(ext);
            }
            cout << "修改资源成功" << endl;
        }
		//删除
        else if (op == 5)
        {
            string rid;
            cout << "资源编号：";
            if (!readStr(rid)) { cout << "输入无效" << endl; continue; }
            lib.delResource(rid);
        }
        // ---------- 用户管理 ----------
        else if (op == 6)
        {
            int type;
            cout << "1 添加学生  2 添加教师，请选择：";
            if (!readInt(type)) { cout << "输入无效" << endl; continue; }
            if (type != 1 && type != 2) { cout << "无效的用户类型" << endl; continue; }

            string uid, name, dep;
            cout << "账号 姓名 院系：";
            if (!readStr(uid) || !readStr(name) || !readStr(dep))
            { cout << "输入无效" << endl; continue; }
            if (lib.isUserIdExist(uid)) { cout << "账号已存在" << endl; continue; }

            if (type == 1) lib.addUser(new Student(uid, name, dep));
            else lib.addUser(new Teacher(uid, name, dep));
            cout << "用户添加成功" << endl;
        }
		//查看全部用户
        else if (op == 7)
        {
            lib.showAllUsers();
        }
        //查看单个用户信息
        else if (op == 8)
        {
            string uid;
            cout << "用户账号：";
            if (!readStr(uid)) { cout << "输入无效" << endl; continue; }
            User* u = lib.findUserById(uid);
            if (u) u->showUserInfo();
            else cout << "找不到该用户" << endl;
        }
        //修改用户信息
        else if (op == 9)
        {
            string uid;
            cout << "用户账号：";
            if (!readStr(uid)) { cout << "输入无效" << endl; continue; }
            User* u = lib.findUserById(uid);
            if (!u) { cout << "找不到该用户" << endl; continue; }

            u->showUserInfo();
            string name, dep;
            int maxbor;
            cout << "新的 姓名 院系 最大借阅数：";
            if (!readStr(name) || !readStr(dep) || !readInt(maxbor))
            { cout << "输入无效" << endl; continue; }
            u->setUserInfo(name, dep, maxbor);
            cout << "用户信息修改成功" << endl;
        }
		//删除用户
        else if (op == 10)
        {
            string uid;
            cout << "用户账号：";
            if (!readStr(uid)) { cout << "输入无效" << endl; continue; }
            lib.delUser(uid);
        }
        // ---------- 借阅管理 ----------
		//借书
        else if (op == 11)
        {
            string uid, rid;
            cout << "用户账号 资源编号：";
            if (!readStr(uid) || !readStr(rid)) { cout << "输入无效" << endl; continue; }
            User* u = lib.findUserById(uid);
            Resource* r = lib.findResById(rid);
            if (u && r) u->borrowBook(r);
            else cout << "用户或资源不存在" << endl;
        }
		//还书
        else if (op == 12)
        {
            string uid, rid;
            cout << "用户账号 归还资源编号：";
            if (!readStr(uid) || !readStr(rid)) { cout << "输入无效" << endl; continue; }
            User* u = lib.findUserById(uid);
            if (u) u->returnBook(rid);
            else cout << "用户不存在" << endl;
        }
		// 查看借阅记录
        else if (op == 13)
        {
            string uid;
            cout << "用户账号：";
            if (!readStr(uid)) { cout << "输入无效" << endl; continue; }
            User* u = lib.findUserById(uid);
            if (u) { u->showUserInfo(); u->showBorrowed(); }
            else cout << "用户不存在" << endl;
        }
        // ---------- 数据管理 ----------
		//保存数据
        else if (op == 14)
        {
            lib.saveResources("res.txt");
        }
		//加载数据
        else if (op == 15)
        {
            lib.loadResources("res.txt");
        }
        else
        {
            cout << "无效选项" << endl;
        }
    }
    return 0;
}

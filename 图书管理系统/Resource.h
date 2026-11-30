#ifndef RESOURCE_H
#define RESOURCE_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Resource
{
protected:
    string id;      // 编号，创建后不允许修改
    string name;    // 书名
    string author;  // 作者
    string press;   // 出版社
    int count;      // 馆藏数量

public:
    Resource(string id = "", string name = "", string author = "", string press = "", int cnt = 0);
    virtual ~Resource() = default;

    virtual void show() const = 0;
    virtual void saveToFile(ostream& os) const = 0;
    virtual bool readFromFile(istream& is) = 0;

    string getId() const;
    string getName() const;
    int getCount() const;
    bool getCanBorrow() const;

    void setCount(int c);
    void setBaseInfo(string name_, string author_, string press_, int cnt_);
};
#endif

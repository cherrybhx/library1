#include "Resource.h"
using namespace std;

Resource::Resource(string id_, string name_, string author_, string press_, int cnt)
    : id(id_), name(name_), author(author_), press(press_), count(cnt > 0 ? cnt : 0)
{
}

string Resource::getId() const { return id; }
string Resource::getName() const { return name; }
int Resource::getCount() const { return count; }
bool Resource::getCanBorrow() const { return count > 0; }
void Resource::setCount(int c)
{
    count = c > 0 ? c : 0;
}

void Resource::setBaseInfo(string name_, string author_, string press_, int cnt_)
{
    name = name_;
    author = author_;
    press = press_;
    count = cnt_ > 0 ? cnt_ : 0;
}

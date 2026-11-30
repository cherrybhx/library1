#include "EBook.h"
using namespace std;

EBook::EBook(string id_, string name_, string author_, string press_, int cnt, string url_)
    : Resource(id_, name_, author_, press_, cnt), url(url_)
{
}

void EBook::show() const
{
    cout << "电子资源  编号:" << id << "  书名:" << name
        << "  作者:" << author << "  出版社:" << press
        << "  链接:" << url << "  馆藏:" << count
        << (getCanBorrow() ? "  可借" : "  不可借") << endl;
}

void EBook::saveToFile(ostream& os) const
{
    os << "EBOOK " << id << ' ' << name << ' ' << author << ' '
       << press << ' ' << count << ' ' << url << '\n';
}

bool EBook::readFromFile(istream& is)
{
    // 类型词 EBOOK 已由外层读走，后面 6 个字段按空格分隔，全部用 >> 读入
    return bool(is >> id >> name >> author >> press >> count >> url);
}

void EBook::setUrl(const string& url_)
{
    url = url_;
}

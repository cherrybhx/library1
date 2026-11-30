#include "Book.h"
using namespace std;

Book::Book(string id_, string name_, string author_, string press_, int cnt, string isbn_)
    : Resource(id_, name_, author_, press_, cnt), isbn(isbn_)
{
}

void Book::show() const
{
    cout << "普通图书  编号:" << id << "  书名:" << name
        << "  作者:" << author << "  出版社:" << press
        << "  ISBN:" << isbn << "  馆藏:" << count
        << (getCanBorrow() ? "  可借" : "  不可借") << endl;
}

void Book::saveToFile(ostream& os) const
{
    os << "BOOK " << id << ' ' << name << ' ' << author << ' '
       << press << ' ' << count << ' ' << isbn << '\n';
}

bool Book::readFromFile(istream& is)
{
    // 类型词 BOOK 已由外层读走，后面 6 个字段按空格分隔，全部用 >> 读入
    return bool(is >> id >> name >> author >> press >> count >> isbn);
}

void Book::setIsbn(const string& isbn_)
{
    isbn = isbn_;
}

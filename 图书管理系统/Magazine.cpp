#include "Magazine.h"
using namespace std;

Magazine::Magazine(string id_, string name_, string author_, string press_, int cnt, string issue_)
    : Resource(id_, name_, author_, press_, cnt), issue(issue_)
{
}

void Magazine::show() const
{
    cout << "期刊杂志  编号:" << id << "  书名:" << name
        << "  作者:" << author << "  出版社:" << press
        << "  期号:" << issue << "  馆藏:" << count
        << (getCanBorrow() ? "  可借" : "  不可借") << endl;
}

void Magazine::saveToFile(ostream& os) const
{
    os << "MAGAZINE " << id << ' ' << name << ' ' << author << ' '
       << press << ' ' << count << ' ' << issue << '\n';
}

bool Magazine::readFromFile(istream& is)
{
    // 类型词 MAGAZINE 已由外层读走，后面 6 个字段按空格分隔，全部用 >> 读入
    return bool(is >> id >> name >> author >> press >> count >> issue);
}

void Magazine::setIssue(const string& issue_)
{
    issue = issue_;
}

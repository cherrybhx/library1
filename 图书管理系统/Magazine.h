#ifndef MAGAZINE_H
#define MAGAZINE_H
#include "Resource.h"
using namespace std;

class Magazine : public Resource
{
private:
    string issue;
public:
    Magazine(string id = "", string name = "", string author = "", string press = "", int cnt = 0, string issue = "");
    ~Magazine() override = default;

    void show() const override;
    void saveToFile(ostream& os) const override;
    bool readFromFile(istream& is) override;

    void setIssue(const string& issue_);
};
#endif

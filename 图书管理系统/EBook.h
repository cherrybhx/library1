#ifndef EBOOK_H
#define EBOOK_H
#include "Resource.h"
using namespace std;

class EBook : public Resource
{
private:
    string url;
public:
    EBook(string id = "", string name = "", string author = "", string press = "", int cnt = 0, string url = "");
    ~EBook() override = default;

    void show() const override;
    void saveToFile(ostream& os) const override;
    bool readFromFile(istream& is) override;

    void setUrl(const string& url_);
};
#endif

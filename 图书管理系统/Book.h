#ifndef BOOK_H
#define BOOK_H
#include "Resource.h"
using namespace std;

class Book : public Resource
{
private:
    string isbn;
public:
    Book(string id = "", string name = "", string author = "", string press = "", int cnt = 0, string isbn = "");
    ~Book() override = default;

    void show() const override;
    void saveToFile(ostream& os) const override;
    bool readFromFile(istream& is) override;

    void setIsbn(const string& isbn_);
};
#endif

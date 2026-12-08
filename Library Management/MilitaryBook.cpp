#include "MilitaryBook.h"
#include <iomanip>
#include <iostream>

MilitaryBook::MilitaryBook(string title, string author, string publisher, string ISBN,
    string id, int stock, int availableCount, string topic)
    : Book(title, author, publisher, ISBN, id, stock, availableCount), topic(topic)
{
}

const char* MilitaryBook::getType() const
{
    return "MilitaryBook";
}

void MilitaryBook::display()
{
    Book::display();
    cout << "Topic      : " << topic << endl;
}

void MilitaryBook::saveDetails(std::ostream& out) const
{
    out << ' ' << std::quoted(topic);
}

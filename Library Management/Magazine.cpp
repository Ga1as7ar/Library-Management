#include "Magazine.h"
#include <iomanip>
#include <iostream>

Magazine::Magazine(string title, string author, string publisher, string ISBN, string id,
    int stock, int availableCount, string issueNumber)
    : Book(title, author, publisher, ISBN, id, stock, availableCount), issueNumber(issueNumber)
{
}

const char* Magazine::getType() const
{
    return "Magazine";
}

void Magazine::display()
{
    Book::display();
    cout << "Issue no.  : " << issueNumber << endl;
}

void Magazine::saveDetails(std::ostream& out) const
{
    out << ' ' << std::quoted(issueNumber);
}

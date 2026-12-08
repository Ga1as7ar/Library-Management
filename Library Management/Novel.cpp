#include "Novel.h"
#include <iomanip>
#include <iostream>

Novel::Novel(string title, string author, string publisher, string ISBN, string id,
    int stock, int availableCount, string genre)
    : Book(title, author, publisher, ISBN, id, stock, availableCount), genre(genre)
{
}

const char* Novel::getType() const
{
    return "Novel";
}

void Novel::display()
{
    Book::display();
    cout << "Genre      : " << genre << endl;
}

void Novel::saveDetails(std::ostream& out) const
{
    out << ' ' << std::quoted(genre);
}

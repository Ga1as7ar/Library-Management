#include "Textbook.h"
#include <iomanip>
#include <iostream>

Textbook::Textbook(string title, string author, string publisher, string ISBN, string id,
    int stock, int availableCount, string subject, string educationLevel)
    : Book(title, author, publisher, ISBN, id, stock, availableCount),
      subject(subject), educationLevel(educationLevel)
{
}

string Textbook::getSubject()
{
    return subject;
}

const char* Textbook::getType() const
{
    return "Textbook";
}

void Textbook::display()
{
    Book::display();
    cout << "Subject    : " << subject << endl;
    cout << "Level      : " << (educationLevel.empty() ? "Unspecified" : educationLevel) << endl;
}

void Textbook::saveDetails(std::ostream& out) const
{
    out << ' ' << std::quoted(subject) << ' ' << std::quoted(educationLevel);
}

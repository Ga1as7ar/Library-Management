#include "Textbook.h"
#include <iostream>

Textbook::Textbook() :Book()
{
	subject = "";
}

Textbook::Textbook(string title, string author, string publisher, string ISBN, string id, int stock, int availableCount, string subject) :Book(title, author, publisher, ISBN, id, stock, availableCount)
{
	this->subject = subject;
}

string Textbook::getSubject()
{
	return subject;
}

void Textbook::display()
{
	Book::display();
	cout << "Subject    : " << subject << endl;
}

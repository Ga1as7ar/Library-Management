#include "Book.h"
#include<iostream>

Book::Book()
{
	title = "";
	author = "";
	publisher = "";
	ISBN = "";
	id = "";
	stock = 0;
	availableCount = 0;
}

Book::Book(string title, string author, string publisher, string ISBN, string id, int stock, int availableCount)//重载构造函数
{
	this->title = title;
	this->author = author;
	this->publisher = publisher;
	this->ISBN = ISBN;
	this->id = id;
	this->stock = stock;
	this->availableCount = availableCount;
}

void Book::display()
{
	cout << "Title      : " << title << endl;
	cout << "ID         : " << id << endl;
	cout << "Stock      : " << stock << endl;
	cout << "Available  : " << availableCount << endl;
}

string Book::getTitle()
{
	return title;
}

string Book::getAuthor()
{
	return author;
}

string Book::getPublisher()
{
	return publisher;
}

string Book::getISBN()
{
	return ISBN;
}

string Book::getId()
{
	return id;
}

int Book::getStock()
{
	return stock;
}

int Book::getAvailableCount()
{
	return availableCount;
}

bool Book::canBorrow()
{
	return availableCount>0;
}

void Book::borrowOne()
{
	if (canBorrow()) {
		availableCount--;
		return;
	}
	else {
		cout << "Error: No available copies to borrow." << endl;
	}
}
	
void Book::returnOne()
{
	if(availableCount<stock){
		availableCount++;
	}
	else{
		cout << "Error: availableCount cannot exceed stock." << endl;
	}
}
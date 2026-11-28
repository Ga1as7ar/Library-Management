#pragma once
#include<string>

using namespace std;

class Book
{
private:
	int stock;
	int availableCount;
	string title;
	string author;
	string publisher;
	string ISBN;
	string id;
public:
	Book();
	Book(string title, string author, string publisher, string ISBN, string id, int stock, int availableCount);
	virtual ~Book() = default;

	string getTitle();
	string getAuthor();
	string getPublisher();
	string getISBN();
	string getId();
	int getStock();
	int getAvailableCount();

	bool canBorrow();
	void borrowOne();
	void returnOne();

	virtual void display();//ÉùÃ÷ÎªÐéº¯Êý

};


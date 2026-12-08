#include "Book.h"
#include <iomanip>
#include<iostream>
using namespace std;
Book::Book()//不带参构造函数 在创建对象时自动初始化 只能存在一个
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
	this->title = title;//this为指向当前对象的指针 明确这是对象的成员变量而非形参 作出区分
	this->author = author;
	this->publisher = publisher;
	this->ISBN = ISBN;
	this->id = id;
	this->stock = stock;
	this->availableCount = availableCount;
}//带参构造函数 创建对象时把我们的参数传入对象里 完成初始化
//多个构造函数-函数的重载

void Book::display()//::为作用域解析运算符 表示这个函数属于Book类
{
	cout << "Title      : " << title << endl;
	cout << "Type       : " << getType() << endl;
	cout << "ID         : " << id << endl;
	cout << "Stock      : " << stock << endl;
	cout << "Available  : " << availableCount << endl;
}

const char* Book::getType() const
{
	return "Book";
}

void Book::saveRecord(ostream& out) const
{
	out << getType() << ' ' << quoted(title) << ' ' << quoted(author)<< ' ' << quoted(publisher) << ' ' << quoted(ISBN)<< ' ' << quoted(id) << ' ' << stock << ' ' << availableCount;
	saveDetails(out);
	out << '\n';
}

void Book::saveDetails(ostream&) const
{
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
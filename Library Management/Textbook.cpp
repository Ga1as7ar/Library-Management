#include "Textbook.h"
#include <iostream>

Textbook::Textbook() :Book()//指定调用基类的无参构造函数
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

void Textbook::display()//如果Book类声明没有用virtual 那么display是重名函数 程序不知道调用的是谁的
//virtual能让程序根据实际对象类型选择与之对应的函数实现
{
	Book::display();
	cout << "Subject    : " << subject << endl;
}

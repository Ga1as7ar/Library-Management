#include "Student.h"//里面包含Book.h所以不需要额外再加include
#include<iostream>

Student::Student() {
	studentid = 0;
	name = "";
}

Student::Student(long long studentid, string name, string password)
{
	this->studentid = studentid;
	this->name = name;
	this->password = password;
}

void Student::borrowBook(Book& book)//依赖关系 用&表示需要修改返回到Book里面的值 如果没有& 那么则无法返回到Book里
{
	for (auto it = BorrowedBooks.begin(); it != BorrowedBooks.end(); ++it)
		//STL-迭代器 访问和遍历元素的工具 一个广义的指针 能够指向容器的一个元素 并通过移动访问其它元素
	{   //使用方式极度类似指针 *it类似普通指针的解引 返回指向的元素
		if (*it == book.getId())
		{
			cout << "You have already borrowed this book!" << endl;
			return;
		}
	}

	if (!book.canBorrow()) {
				cout << "This book is not available for borrowing." << endl;
				return;
	}
	else {
		book.borrowOne();
		cout << "Book borrowed successfully." << endl;
		BorrowedBooks.push_back(book.getId()); // 将书籍id添加到BorrowedBooks中
		return;
	}
}

void Student::returnBook(Book& book)
{
	for(auto it=BorrowedBooks.begin(); it!=BorrowedBooks.end(); ++it) {
		if(*it == book.getId()) {
			book.returnOne();
			BorrowedBooks.erase(it);//erase接收的就是迭代器 而非数组下标
			cout << "Book returned successfully." << endl;
			return;//为什么需要立刻return？ 如果继续执行++it 可能产生未定义行为
		}
	}
	cout << "This book was not borrowed by the student." << endl;
}

void Student::resBooks(string id)
{
	BorrowedBooks.push_back(id);
}

vector<string> Student::getBorrowedBooks()
{
	return BorrowedBooks;
}

long long Student::getStudentId()
{
	return studentid;
}

string Student::getName()
{
	return name;
}

string Student::getPassword()
{
	return password;
}

bool Student::checkPassword(string password)
{
	return this->password == password;
}

bool Student::getIsAdmin()
{
	return isAdmin;
}

void Student::setAdmin(bool admin)
{
	isAdmin = admin;
}

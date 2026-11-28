#include "Student.h"//里面包含Book.h所以不需要额外再加include
#include<iostream>
Student::Student() {
	studentid = 0;
	name = "";
}

Student::Student(long long studentid, string name)
{
	this->studentid = studentid;
	this->name = name;
}

void Student::borrowBook(Book& book)//依赖关系 用&表示需要修改返回到Book里面的值 如果没有& 那么则无法返回到Book里
{
	for (string id : BorrowedBooks)
	{
		if (id == book.getId())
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
			BorrowedBooks.erase(it);
			cout << "Book returned successfully." << endl;
			return;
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
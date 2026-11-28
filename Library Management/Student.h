#pragma once
#include"Book.h"
#include<string>
#include<vector>

using namespace std;
class Student
{
private:
	long long studentid;
	string name;
	vector<string> BorrowedBooks; //´æ´¢½èÔÄµÄÊé¼®id
public:
	Student();
	Student(long long studentid, string name);

	void borrowBook(Book& book);
	void returnBook(Book& book);
	vector<string> getBorrowedBooks();
	void resBooks(string id);
};


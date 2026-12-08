#pragma once
#include"Book.h"
#include<string>
#include<vector>

using namespace std;
class Student//与Book为依赖关系 Student要使用并且改变Book
{
private:
	long long studentid;
	string name;
	vector<string> BorrowedBooks; //存储借阅的书籍id
	string password;

	bool isAdmin = false;
public:
	Student();
	Student(long long studentid, string name, string password);

	void borrowBook(Book& book);//使用了Book 并且还调用了Book的成员函数 &为引用传参 而非新建一个Book
	void returnBook(Book& book);//&可以理解为原来对象的另一个名字 有了& 修改的就会返回到原对象 实现修改
	vector<string> getBorrowedBooks();
	void resBooks(string id);

	bool checkPassword(string password);
	long long getStudentId();
	string getName();
	string getPassword();

	bool getIsAdmin();
	void setAdmin(bool admin);
};


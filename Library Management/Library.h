#pragma once
#include "Book.h"
#include <vector>
#include <string>
#include "Student.h"
//组合关系
class Library
{
private:
	vector<Book*> books;//library拥有并管理多个Book对象 还负责它们的销毁
public:
	vector<Student> students;

	Library() = default;
	Library(const Library&) = delete;
	Library& operator=(const Library&) = delete;
	~Library();//销毁 释放内存
	// 添加成功后，Library 接管图书对象的所有权。
	bool addBook(Book& book);
	void showAllBooks();//多态 相同的接口 实际行为却不一样
	bool deleteBook(string id);
	Book* findBook(string title);
	Book* findBookById(string id);

	bool saveFile(string filename);
	bool loadFile(string filename);
	bool saveStudents(string filename);
	bool loadStudents(string filename);

	Student* findStudent(long long id);
	bool registerStudent(long long id, string name, string password);
	Student* login(long long id, string password);
};


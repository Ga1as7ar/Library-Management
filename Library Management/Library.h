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
	~Library();//销毁 释放内存
	bool addBook(Book& book);
	void showAllBooks();//多态 相同的接口 实际行为却不一样
	bool deleteBook(string id);
	Book* findBook(string title);
	Book* findBookById(string id);

	void saveFile(string filename, Student& student);
	void loadFile(string filename, Student& student);
};


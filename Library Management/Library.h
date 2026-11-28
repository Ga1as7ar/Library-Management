#pragma once
#include "Book.h"
#include <vector>
#include <string>
#include "Student.h"

class Library
{
private:
	vector<Book*> books;
public:
	~Library();
	bool addBook(Book& book);
	void showAllBooks();
	bool deleteBook(string title);
	Book* findBook(string title);
	Book* findBookById(string id);

	void saveFile(string filename, Student& student);
	void loadFile(string filename, Student& student);
};


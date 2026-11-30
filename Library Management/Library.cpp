#include "Library.h"
#include "Textbook.h"
#include <iostream>
#include <fstream>
#include <filesystem>
using namespace std;

Library::~Library()
{
    for (Book* book : books)
    {
        delete book;
    }

    books.clear();
}

bool Library::addBook(Book& book)
{
    for (Book* b : books)
    {
        if (b->getTitle() == book.getTitle())
        {
            cout << "Error: Duplicate book title!" << endl;
            return false;
        }

        if (b->getId() == book.getId())
        {
            cout << "Error: Duplicate book ID!" << endl;
            return false;
        }
    }

    books.push_back(&book);

    cout << "Book added successfully!" << endl;
    return true;
}

void Library::showAllBooks()
{
    if (books.empty())
    {
        cout << "[INFO] The library is empty." << endl;
        return;
    }

    for (Book* book : books)//每次循环都是同一条语句 但实际调用的函数可能不同
    {
        book->display();//Book即调用Book的display Textbook即调用Textbook的display
        cout << "------------------------------------" << endl;
    }

    cout << "Sum: " << books.size() << endl;
}

bool Library::deleteBook(string title)
{
    for (auto it = books.begin(); it != books.end(); ++it)
    {
        Book* book = *it;

        if (book->getTitle() == title)
        {
            // 判断是否存在尚未归还的图书
            if (book->getAvailableCount() != book->getStock())
            {
                cout << "Error: The book has not been fully returned!"
                    << endl;
                return false;
            }

            delete book;
            books.erase(it);

            cout << "Book deleted successfully!" << endl;
            return true;
        }
    }

    cout << "Book not found!" << endl;
    return false;
}

Book* Library::findBook(string title)
{
    for (Book* book : books)
    {
        if (book->getTitle() == title)
        {
            return book;
        }
    }
    return nullptr;
}

Book* Library::findBookById(string id)
{
    for (Book* book : books)
    {
        if (book->getId() == id)
            return book;
    }

    return nullptr;
}

void Library::saveFile(string filename, Student& student){
    ofstream file(filename);//写入文件

    if (!file.is_open())
    {
        cout << "Failed to open the file!" << endl;
        return;
    }

    file << books.size() << endl;//保存图书总数量

	for (Book* book : books){
		Textbook* textbook = dynamic_cast<Textbook*>(book);//检查是不是textbook 动态类型转换

		if (textbook != nullptr) {
			file << "Textbook ";//说明转换成功，是textbook
		}
		else {
			file << "Book ";//转换失败，是Book
		}

    file << book->getTitle() << " "<< book->getAuthor() << " " << book->getPublisher() << " "<< book->getISBN() << " "<< book->getId() << " "<< book->getStock() << " "<< book->getAvailableCount();//保存图书基本属性

        if (textbook != nullptr)//如果是教材，额外保存特殊属性
        {
            file << " " << textbook->getSubject();
        }

        file << endl;
    }

    for (string id : student.getBorrowedBooks())
    {
        file << id << " ";
    }

    file << endl;
    file.close(); //关闭文件

    cout << "Save successfully!" << endl;
}




void Library::loadFile(string filename, Student& student)
{
    if (!filesystem::exists(filename))
    {
        ofstream file(filename);

        if (!file.is_open())
        {
            cout << "[ERROR] File creation failed!" << endl;
            return;
        }

        file << 0 << endl;
        file.close();
    }

    ifstream file(filename);

    if (!file.is_open()){
        cout << "[ERROR] File opening failed!" << endl;
        return;
    }
    else {
        cout << "File opening successfully！" << endl;
    }

    int count;
    file >> count;

    for (int i = 0; i < count; i++) {
        string type;
        string title, author, publisher, ISBN, id;
        int stock, availableCount;

        file >> type >> title >> author >> publisher >> ISBN >> id >> stock >> availableCount;

        if (type == "Book") {
            books.push_back(new Book(title, author, publisher, ISBN, id, stock, availableCount));
        }

        else if (type == "Textbook") {
            string subject;
            file >> subject;

            books.push_back(new Textbook(title, author, publisher, ISBN, id, stock, availableCount, subject));
        }

        else {
            return;
        }
    } 
    string id;

    while (file >> id)
    {
        student.resBooks(id);
    }

    file.close();
}
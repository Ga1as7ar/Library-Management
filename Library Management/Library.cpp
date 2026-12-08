#include "Library.h"
#include "Magazine.h"
#include "MilitaryBook.h"
#include "Novel.h"
#include "Textbook.h"
#include <iostream>
#include <fstream>
#include <filesystem>
#include <iomanip>
#include <memory>
#include <sstream>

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

        if (b->getISBN() == book.getISBN())
        {
            cout << "Error: Duplicate book ISBN!" << endl;
            return false;
        }

        if (b->getId() == book.getId())
        {
            cout << "Error: Duplicate book ID!" << endl;
            return false;
        }
    }

    books.push_back(&book);//取地址运算符 取得地址并存入容器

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

bool Library::deleteBook(string id)
{
    for (auto it = books.begin(); it != books.end(); ++it)//books里存的是指针 所有*it代表的是指针
    {
        Book* book = *it;//指针对应指针 把指针复制一份方便操作 但需要手动销毁

        if (book->getId() == id)
        {
            // 判断是否存在尚未归还的图书
            if (book->getAvailableCount() != book->getStock())
            {
                cout << "Error: The book has not been fully returned!"
                    << endl;
                return false;
            }

            delete book;//删掉图书对象 delete释放指针指向的对象
            books.erase(it);//对象被删除了 容器里的指针还存在并且悬空 必须释放它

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
            return book;//返回的是指针而非对象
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
namespace
{
    const char* const catalogVersion = "LIBRARY_V2";

    unique_ptr<Book> readBookRecord(istream& input, bool legacy)
    {
        // 用引号保留字段内部的空格。
        auto readText = [&](string& value) -> bool
        {
            if (legacy)
                return static_cast<bool>(input >> value);

            return static_cast<bool>(input >> quoted(value));
        };

        string type, title, author, publisher, ISBN, id;
        int stock, availableCount;
        if (!(input >> type) || !readText(title) || !readText(author)
            || !readText(publisher) || !readText(ISBN) || !readText(id)
            || !(input >> stock >> availableCount)
            || id.empty() || id.find_first_of(" \t\r\n\v\f") != string::npos
            || stock < 0 || availableCount < 0 || availableCount > stock)
        {
            return nullptr;
        }

        if (type == "Book")
            return make_unique<Book>(title, author, publisher, ISBN, id, stock, availableCount);

        if (type == "Textbook")
        {
            string subject, educationLevel;
            if (!readText(subject) || (!legacy && !readText(educationLevel)))
                return nullptr;

            return make_unique<Textbook>(title, author, publisher, ISBN, id,
                stock, availableCount, subject, educationLevel);
        }

        if (legacy)
            return nullptr;

        string detail;
        if (!readText(detail))
            return nullptr;

        if (type == "Novel")
            return make_unique<Novel>(title, author, publisher, ISBN, id, stock, availableCount, detail);

        if (type == "Magazine")
            return make_unique<Magazine>(title, author, publisher, ISBN, id, stock, availableCount, detail);

        if (type == "MilitaryBook")
            return make_unique<MilitaryBook>(title, author, publisher, ISBN, id, stock, availableCount, detail);

        return nullptr;
    }
}

bool Library::saveFile(string filename)
{
    filesystem::path temporary = filename;
    temporary += ".tmp";

    ofstream file(temporary);
    if (!file)
    {
        cout << "[ERROR] Could not open the temporary library file." << endl;
        return false;
    }

    file << catalogVersion << ' ' << books.size() << '\n';
    for (Book* book : books)
        book->saveRecord(file);

    file.close();
    if (file)
    {
        error_code error;
        filesystem::rename(temporary, filename, error);
        if (!error)
        {
            cout << "Save successfully!" << endl;
            return true;
        }
    }

    error_code cleanupError;
    filesystem::remove(temporary, cleanupError);
    cout << "[ERROR] Could not save the library file." << endl;
    return false;
}

bool Library::loadFile(string filename)
{
    error_code error;
    bool exists = filesystem::exists(filename, error);
    if (error)
    {
        cout << "[ERROR] Could not check the library file." << endl;
        return false;
    }

    if (!exists)
    {
        ofstream emptyFile(filename);
        emptyFile << catalogVersion << " 0\n";
        emptyFile.close();
        if (!emptyFile)
        {
            cout << "[ERROR] Could not create the library file." << endl;
            return false;
        }
    }

    ifstream file(filename);
    if (!file)
    {
        cout << "[ERROR] Could not open the library file." << endl;
        return false;
    }

    file >> ws;
    bool legacy = file.peek() != 'L';
    string format;
    int count;
    if ((!legacy && (!(file >> format) || format != catalogVersion))
        || !(file >> count) || count < 0)
    {
        cout << "[ERROR] Invalid library file header." << endl;
        return false;
    }

    string line;
    if (!legacy)
    {
        getline(file, line);
        if (line.find_first_not_of(" \t\r") != string::npos)
        {
            cout << "[ERROR] Invalid library file header." << endl;
            return false;
        }
    }

    Library loaded;
    for (int i = 0; i < count; ++i)
    {
        unique_ptr<Book> book;
        if (legacy)
        {
            book = readBookRecord(file, true);
        }
        else if (getline(file, line))
        {
            istringstream record(line);
            book = readBookRecord(record, false);
            if (book && !(record >> ws).eof())
                book.reset();
        }

        if (!book)
        {
            cout << "[ERROR] Invalid book record " << i + 1 << '.' << endl;
            return false;
        }

        loaded.books.push_back(book.get());
        book.release();
    }

    file >> ws;
    if (!file.eof() || file.bad())
    {
        cout << "[ERROR] Unexpected data after the book records." << endl;
        return false;
    }

    // 全部读成功后才替换馆藏，读取失败时由 loaded 释放临时对象。
    books.swap(loaded.books);
    cout << "File opened successfully." << endl;
    return true;
}

Student* Library::findStudent(long long id)
{
    for (Student& student : students)
    {
        if (student.getStudentId() == id)
            return &student;
    }
    return nullptr;
}

bool Library::registerStudent(long long id, string name, string password)
{
    if (findStudent(id) != nullptr)
        return false;

    students.push_back(Student(id, name, password));
    return true;
}

Student* Library::login(long long id, string password)
{
    Student* student = findStudent(id);

    if (student != nullptr && student->checkPassword(password))
        return student;

    return nullptr;
}

bool Library::saveStudents(string filename)
{
    ofstream file(filename);
    if (!file.is_open())
        return false;

    file << students.size() << endl;

    for (Student& student : students)
    {
        vector<string> ids = student.getBorrowedBooks();

        file << student.getStudentId() << " " << student.getName() << " " << student.getPassword() << " " << student.getIsAdmin() << " " << ids.size() << " ";

        for (string id : ids)
            file << id << " ";

        file << endl;
    }

    file.close();
    return !file.fail();
}

bool Library::loadStudents(string filename)
{
    ifstream file(filename);
    int count;
    if (!(file >> count) || count < 0)
        return false;

    vector<Student> loaded;

    for (int i = 0; i < count; i++)
    {
        long long id;
        string name, password;
        bool admin;
        int borrowedCount;

        if (!(file >> id >> name >> password >> admin >> borrowedCount)|| borrowedCount < 0)
            return false;

        Student student(id, name, password);
        student.setAdmin(admin);

        for (int j = 0; j < borrowedCount; j++)
        {
            string bookId;
            if (!(file >> bookId))
                return false;

            student.resBooks(bookId);
        }

        loaded.push_back(student);
    }

    students.swap(loaded);
    return true;
}
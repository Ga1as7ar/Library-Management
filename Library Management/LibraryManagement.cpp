// Library Management.cpp主程序：业务调度
//启动创建图书馆和学生对象->读取TXT 加载基础数据->进入while循环 显示主菜单执行业务->接收用户指令 调用成员函数->over退出循环->自动执行析构函数
//版本2.10
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include "Book.h"
#include "Student.h"
#include "Textbook.h"
#include "Library.h"
#include "Magazine.h"
#include "MilitaryBook.h"
#include "Novel.h"
using namespace std;

Student* loginMenu(Library& library)
{
    string op;
    long long id;
    string name, password;

    while (true)
    {
        cout << "\n===== Login Management =====\n";
        cout << "01. Login\n";
        cout << "02. Register\n";
        cout << "over. Exit\n";

        cout << "Select operation: ";
        if (!(cin >> op) || op == "over")
            return nullptr;

        if (op == "01")
        {
            cout << "Id and Password：";
            if (!(cin >> id >> password)) {
                cout << "ERROR: Invalid input!" << endl;
                return 0;
            }

			Student* student = library.login(id, password);//账号ID是否存在 存在则检查密码是否正确 返回指针

            if (student != nullptr)
            {
                cout << "Success！\n";
                return student;
            }

            cout << "False！\n";
        }
        else if (op == "02")
        {
            cout << "id name password：";
            if (!(cin >> id >> name >> password))
                return nullptr;

            if (library.registerStudent(id, name, password))
            {
                if (library.saveStudents("students.txt"))
                    cout << "Success！\n";
                else
                    cout << "Fail！\n";
            }
            else
                cout << "Exsit！\n";
        }
    }
}

namespace
{
    bool readBookText(const char* prompt, string& value)
    {
        cout << prompt;
        if (!getline(cin, value))
            return false;

        const char* whitespace = " \t\r\n\v\f";
        const auto first = value.find_first_not_of(whitespace);
        if (first == string::npos)
        {
            cout << "This field cannot be empty." << endl;
            return false;
        }

        value = value.substr(first, value.find_last_not_of(whitespace) - first + 1);
        return true;
    }

    unique_ptr<Book> readNewBook()
    {
        string type;
        cout << "1. Normal book\n"
             << "2. Textbook\n"
             << "3. Novel\n"
             << "4. Magazine\n"
             << "5. Military book\n";

        if (!readBookText("Select book type: ", type))
            return nullptr;

        if (type.size() != 1 || type.front() < '1' || type.front() > '5')
        {
            cout << "Invalid book type!" << endl;
            return nullptr;
        }

        string title, author, publisher, ISBN, id, stockText;
        if (!readBookText("Title: ", title) || !readBookText("Author: ", author)
            || !readBookText("Publisher: ", publisher) || !readBookText("ISBN: ", ISBN)
            || !readBookText("ID: ", id))
        {
            return nullptr;
        }

        if (id.find_first_of(" \t\r\n\v\f") != string::npos)
        {
            cout << "Book ID cannot contain spaces." << endl;
            return nullptr;
        }

        if (!readBookText("Stock: ", stockText))
            return nullptr;

        int stock;
        istringstream stockInput(stockText);
        if (!(stockInput >> stock) || stock <= 0 || !(stockInput >> ws).eof())
        {
            cout << "Invalid stock!" << endl;
            return nullptr;
        }

        string detail;
        switch (type.front())
        {
        case '1':
            return make_unique<Book>(title, author, publisher, ISBN, id, stock, stock);

        case '2':
        {
            string educationLevel;
            if (!readBookText("Subject: ", detail) || !readBookText("Education level: ", educationLevel))
                return nullptr;
            return make_unique<Textbook>(title, author, publisher, ISBN, id, stock, stock,
                detail, educationLevel);
        }

        case '3':
            if (!readBookText("Genre: ", detail))
                return nullptr;
            return make_unique<Novel>(title, author, publisher, ISBN, id, stock, stock, detail);

        case '4':
            if (!readBookText("Issue number: ", detail))
                return nullptr;
            return make_unique<Magazine>(title, author, publisher, ISBN, id, stock, stock, detail);

        case '5':
            if (!readBookText("Military topic: ", detail))
                return nullptr;
            return make_unique<MilitaryBook>(title, author, publisher, ISBN, id, stock, stock, detail);
        }

        return nullptr;
    }
}

int main()
{
    Library library;

    if (!library.loadFile("library.txt"))
        return 1;
    library.loadStudents("students.txt");

    Student* currentStudent = loginMenu(library);

    if (currentStudent == nullptr)
        return 0;

    string op;

    while (true)
    {
        cout << "\n";
        cout << "====================================" << endl;
        cout << "     LIBRARY MANAGEMENT SYSTEM      " << endl;
        cout << "====================================" << endl;
        cout << "  01 | Find a book" << endl;
        cout << "  02 | Borrow a book" << endl;
        cout << "  03 | Return a book" << endl;
        cout << "  04 | Show borrowed books" << endl;
        cout << "  05 | Add a book" << endl;
        cout << "  06 | Delete a book" << endl;
        cout << "  07 | Show all books" << endl;
        cout << "------------------------------------" << endl;
        cout << "  over | Exit system" << endl;
        cout << "====================================" << endl;

        cout << "Select operation: ";

        if (!(cin >> op))//检查输入是否读取失败
            break;

        if (op == "over")
        {
            cout << "\n====================================" << endl;
            cout << "    Thank you for using Library!    " << endl;
            cout << "             Goodbye!               " << endl;
            cout << "====================================" << endl;
            break;
        }

        // 各个操作:

        if (op == "01")
        {
            cout << "\n[01] FIND A BOOK" << endl;
            cout << "------------------------------------" << endl;

            string title;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (!readBookText("Please enter the book title: ", title))
                continue;

            Book* book = library.findBook(title);//返回的是指针 所以用Book* book接住

            if (book != nullptr)
            {
                book->display();
            }
            else
            {
                cout << "[ERROR] Book not found!" << endl;
            }
        }

        else if (op == "02")
        {
            cout << "\n[02] BORROW A BOOK" << endl;
            cout << "------------------------------------" << endl;

            string title;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (!readBookText("Please enter the book title: ", title))
                continue;

            Book* book = library.findBook(title);//申明图书指针 获得这个图书对象的地址

            if (book != nullptr)
            {
                currentStudent->borrowBook(*book);//解引 把图书原对象传入到学生 
                //borrowBook(Book& book)通过接引接收原对象并可以实现修改返回到原对象
                if (!library.saveFile("library.txt"))
                    return 1;
                if (!library.saveStudents("students.txt"))
                {
                    cout << "[ERROR] Could not save the student file." << endl;
                    return 1;
                }
            }
            else
            {
                cout << "Book not found!" << endl;
            }
        }

        else if (op == "03")
        {
            cout << "\n[03] RETURN A BOOK" << endl;
            cout << "------------------------------------" << endl;

            string title;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (!readBookText("Please enter the book title: ", title))
                continue;

            Book* book = library.findBook(title);

            if (book != nullptr)
            {
                currentStudent->returnBook(*book);
                if (!library.saveFile("library.txt"))
                    return 1;
                if (!library.saveStudents("students.txt"))
                {
                    cout << "[ERROR] Could not save the student file." << endl;
                    return 1;
                }
            }
            else
            {
                cout << "Book not found!" << endl;
            }
        }
        else if (op == "04")
        {
            cout << "\n[04] BORROWED BOOKS" << endl;
            cout << "------------------------------------" << endl;

            if (currentStudent->getBorrowedBooks().empty())
            {
                cout << "No borrowed books!" << endl;
            }
            else
            {
                cout << "----- Borrowed Books -----" << endl;

                for (string id : currentStudent->getBorrowedBooks())
                {
                    Book* book = library.findBookById(id);

                    if (book != nullptr)
                    {
                        cout << "Title : " << book->getTitle() << endl;
                        cout << "ID    : " << book->getId() << endl;
                        cout << "------------------------------------" << endl;
                    }
                }
                cout << "Total borrowed: " << currentStudent->getBorrowedBooks().size() << endl;
            }
        }

        else if (op == "05")
        {
            if (!currentStudent->getIsAdmin())
            {
                cout << "ERROR: Permission denied!" << endl;
                continue;
            }

            cout << "\n[05] ADD A BOOK" << endl;
            cout << "------------------------------------" << endl;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            unique_ptr<Book> book = readNewBook();
            if (book && library.addBook(*book))
            {
                book.release(); // 添加成功后由 Library 负责销毁。
                if (!library.saveFile("library.txt"))
                    return 1;
            }
        }

        else if (op == "06")
        {
            if (!currentStudent->getIsAdmin())
            {
                cout << "ERROR: Permission denied!" << endl;
                continue;
            }

            cout << "\n[06] DELETE A BOOK" << endl;
            cout << "------------------------------------" << endl;

            string id;

            cout << "Please enter the book id: ";
            cin >> id;

            if (library.deleteBook(id) && !library.saveFile("library.txt"))
                return 1;
        }

        else if (op == "07")
        {
            cout << "\n[07] LIBRARY COLLECTION" << endl;
            cout << "------------------------------------" << endl;

            library.showAllBooks();
        }
        else
        {
            cout << "Invalid operation!" << endl;
        }
    }
    return 0;
}
/*
STL知识点：
vector动态数组容器 负责存储借阅记录和馆藏
push_back()在末尾添加元素
erase()删除指定的元素
begin()返回首元素迭代器 遍历容器
end()尾后迭代器 用于判断遍历是否结束
size()获取元素数量
empty()判断容器是否为空
clear()清空容器 析构时清理容器
iterator迭代器 访问遍历容器元素 执行删除遍历元素
*/
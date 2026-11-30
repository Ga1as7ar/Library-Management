// Library Management.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include "Book.h"
#include "Student.h"
#include "Textbook.h"
#include "Library.h"

int main()
{
    Library library;
    Student student(5120255017, "ZhouXK");

    library.loadFile("library.txt", student);

    string op;

    while (true)
    {
        cout << "\n\n";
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

        if (!(cin >> op))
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

            cout << "Please enter the book title: ";
            cin >> title;

            Book* book = library.findBook(title);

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
            cout << "Please enter the book title: ";
            cin >> title;

            Book* book = library.findBook(title);//申明图书指针 获得这个图书对象的地址

            if (book != nullptr)
            {
                student.borrowBook(*book);//解引 把图书原对象传入到学生 
                //borrowBook(Book& book)通过接引接收原对象并可以实现修改返回到原对象
                library.saveFile("library.txt", student);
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
            cout << "Please enter the book title: ";
            cin >> title;

            Book* book = library.findBook(title);

            if (book != nullptr)
            {
                student.returnBook(*book);
                library.saveFile("library.txt", student);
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

            if (student.getBorrowedBooks().empty())
            {
                cout << "No borrowed books!" << endl;
            }
            else
            {
                cout << "----- Borrowed Books -----" << endl;

                for (string id : student.getBorrowedBooks())
                {
                    Book* book = library.findBookById(id);

                    if (book != nullptr)
                    {
                        cout << "Title : " << book->getTitle() << endl;
                        cout << "ID    : " << book->getId() << endl;
                        cout << "------------------------------------" << endl;
                    }
                }
                cout << "Total borrowed: " << student.getBorrowedBooks().size() << endl;
            }
        }

        else if (op == "05")
        {
            cout << "\n[05] ADD A BOOK" << endl;
            cout << "------------------------------------" << endl;

            string type;
            string title, author, publisher, ISBN, id;
            int stock;

            cout << "1. Normal book" << endl;
            cout << "2. Textbook" << endl;
            cout << "Select book type: ";
            cin >> type;

            if (type != "1" && type != "2")
            {
                cout << "Invalid book type!" << endl;
                continue;
            }

            cout << "Title: ";
            cin >> title;

            cout << "Author: ";
            cin >> author;

            cout << "Publisher: ";
            cin >> publisher;

            cout << "ISBN: ";
            cin >> ISBN;

            cout << "ID: ";
            cin >> id;

            cout << "Stock: ";
            if (!(cin >> stock) || stock <= 0)
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid stock!" << endl;
                continue;
            }

            Book* book = nullptr;

            if (type == "1")
            {
                book = new Book(title, author, publisher, ISBN, id, stock, stock);
            }
            else
            {
                string subject;

                cout << "Subject: ";
                cin >> subject;

                book = new Textbook(title, author, publisher, ISBN, id, stock, stock, subject);
            }

            if (library.addBook(*book))
            {
                library.saveFile("library.txt", student);
            }
            else
            {
                delete book;
            }
        }

        else if (op == "06")
        {
            cout << "\n[06] DELETE A BOOK" << endl;
            cout << "------------------------------------" << endl;

            string title;

            cout << "Please enter the book title: ";
            cin >> title;

            if (library.deleteBook(title))
            {
                library.saveFile("library.txt", student);
            }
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
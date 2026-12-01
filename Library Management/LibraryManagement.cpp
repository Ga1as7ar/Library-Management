// Library Management.cpp主程序：业务调度
//启动创建图书馆和学生对象->读取TXT 加载基础数据->进入while循环 显示主菜单执行业务->接收用户指令 调用成员函数->over退出循环->自动执行析构函数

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

            cout << "Please enter the book title: ";
            cin >> title;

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
            if (!(cin >> stock) || stock <= 0)//如果输入不合法
            {
                cin.clear();//清除输入的错误状态
                cin.ignore(10000, '\n');//丢掉输入缓存区的残余数据 最多丢10000个字符 遇到换行就停止
                cout << "Invalid stock!" << endl;
                continue;
            }

            Book* book = nullptr;//动态创建图书指针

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

            if (library.addBook(*book))//把图书指针解引传入addBook addBook(Book& book)引用接收原图书对象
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

            string id;

            cout << "Please enter the book id: ";
            cin >> id;

            if (library.deleteBook(id))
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
/*
STL知识点：
vector动态数组容器 负责存储借阅记录和馆藏
push_back()在末尾添加元素
erase()删除指定的元素
begin()首元素迭代器 遍历容器
end()尾后迭代器 用于判断遍历是否结束
size()获取元素数量
empty()判断容器是否为空
clear()清空容器 析构时清理容器
iterator迭代器 访问遍历容器元素 执行删除遍历元素
*/
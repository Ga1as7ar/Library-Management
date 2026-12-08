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
//文件持久化
void Library::saveFile(string filename)
{
    ofstream file(filename);//默认覆盖写入文件

    if (!file.is_open())//文件是否处于打开状态
    {
        cout << "Failed to open the file!" << endl;
        return;
    }

    file << books.size() << endl;//保存图书总数量

	for (Book* book : books){
		Textbook* textbook = dynamic_cast<Textbook*>(book);//检查是不是textbook 动态类型转换 失败则返回空
    
		if (textbook != nullptr) {
			file << "Textbook ";//说明转换成功，是textbook
		}
		else {
			file << "Book ";//转换失败，是Book
		}

    file << book->getTitle() << " "<< book->getAuthor() << " " << book->getPublisher() << " "<< book->getISBN() << " "<< book->getId() << " "<< book->getStock() << " "<< book->getAvailableCount();//保存图书基本属性

        if (textbook != nullptr)//如果是教材，则额外保存特殊属性
        {
            file << " " << textbook->getSubject();
        }

        file << endl;
    }

    file << endl;
    file.close(); //关闭文件

    cout << "Save successfully!" << endl;
}




void Library::loadFile(string filename)
{
    if (!filesystem::exists(filename))//先判断文件是否存在 不存在则先创建一个空的文件 提示已创建成功
    {
        ofstream file(filename);

        if (!file.is_open())
        {
            cout << "[ERROR] File creation failed!" << endl;//创建了文件还打不开说明创建失败了
            return;
        }

        file << 0 << endl;//合法初始化为0
        file.close();
    }

    ifstream file(filename);//开始读取文件

    if (!file.is_open()){
        cout << "[ERROR] File opening failed!" << endl;
        return;
    }
    else {
        cout << "File opening successfully！" << endl;
    }

    int count;
    file >> count;//读取图书总数 赋给count方便后续操作

    for (int i = 0; i < count; i++) {//循环读取每一本图书信息 读取每一本书信息创建对应类型的图书放入容器内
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

    file.close();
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
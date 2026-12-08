#pragma once
#include <iosfwd>
#include<string>

using namespace std;
/*类与对象：将现实的图书抽象为一个类 通过数据成员描述属性 成员函数描述行为 
把这些包装起来 易于实现 方便清晰 一目了然 不易混乱*/
class Book
{
private://隐藏内部数据 使用public提供外部访问接口 体现了封装
	int stock;
	int availableCount;
	string title;
	string author;
	string publisher;
	string ISBN;
	string id;
public:
	Book();
	Book(string title, string author, string publisher, string ISBN, string id, int stock, int availableCount);
	virtual ~Book() = default;//析构函数 对象销毁时自动调用 清理对象占用的资源 Eg：释放动态分配的内存

	string getTitle();
	string getAuthor();
	string getPublisher();
	string getISBN();
	string getId();
	int getStock();
	int getAvailableCount();

	bool canBorrow();
	void borrowOne();
	void returnOne();

	virtual void display();//声明为虚函数 体现多态 派生类可以重写它 方便也灵活
	virtual const char* getType() const;
	void saveRecord(std::ostream& out) const;
	//类内声明 类外实现 提高代码可读性 便于维护

protected:
	virtual void saveDetails(std::ostream& out) const;
};


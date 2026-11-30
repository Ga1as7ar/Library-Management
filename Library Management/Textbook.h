#pragma once
#include"Book.h"

class Textbook: public Book//继承关系! Book是基类 Textbook是派生类，增加subject属性 公有继承方式
{
	private:
		string subject;
	public:
		Textbook();
		Textbook(string title, string author, string publisher, string ISBN, string id, int stock, int availableCount, string subject);
		string getSubject();

		void display() override;//override为覆写 重新实现这个函数 其实不写也可以 只需要正确重写基类的虚函数
};
//继承机制 在已有类的基础上建立新类 复用已有成员 并扩展新功能
/*共有继承：正常标准继承 private不可直接访问
protected继承：private不可直接访问 其余类型转换为protected
私有继承：private不可直接访问 其余类型转换为private*/
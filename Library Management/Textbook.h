#pragma once
#include"Book.h"

class Textbook: public Book//继承关系!Book是基类 Textbook是派生类，增加了subject属性
{
	private:
		string subject;
	public:
		Textbook();
		Textbook(string title, string author, string publisher, string ISBN, string id, int stock, int availableCount, string subject);
		string getSubject();

		void display() override;
};


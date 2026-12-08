#pragma once
#include "Book.h"

class Textbook : public Book
{
private:
    string subject;
    string educationLevel;

public:
    Textbook() = default;
    Textbook(string title, string author, string publisher, string ISBN, string id,
        int stock, int availableCount, string subject, string educationLevel = "");
    string getSubject();

    const char* getType() const override;
    void display() override;

protected:
    void saveDetails(std::ostream& out) const override;
};

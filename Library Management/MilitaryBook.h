#pragma once
#include "Book.h"

class MilitaryBook : public Book
{
private:
    string topic;

public:
    MilitaryBook(string title, string author, string publisher, string ISBN, string id,
        int stock, int availableCount, string topic);

    const char* getType() const override;
    void display() override;

protected:
    void saveDetails(std::ostream& out) const override;
};

#pragma once
#include "Book.h"

class Magazine : public Book
{
private:
    string issueNumber;

public:
    Magazine(string title, string author, string publisher, string ISBN, string id,
        int stock, int availableCount, string issueNumber);

    const char* getType() const override;
    void display() override;

protected:
    void saveDetails(std::ostream& out) const override;
};

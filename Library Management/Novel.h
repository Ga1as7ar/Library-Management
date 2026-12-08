#pragma once
#include "Book.h"

class Novel : public Book
{
private:
    string genre;

public:
    Novel(string title, string author, string publisher, string ISBN, string id,
        int stock, int availableCount, string genre);

    const char* getType() const override;
    void display() override;

protected:
    void saveDetails(std::ostream& out) const override;
};

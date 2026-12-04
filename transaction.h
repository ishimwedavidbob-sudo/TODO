#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>
#include "book.h"
#include "patron.h"
#include "date.h"

class Transaction
{
private:
    Book book;
    Patron patron;
    std::string activity;
    Date date;

public:
    Transaction();

    Transaction(const Book& b,
                const Patron& p,
                const std::string& act,
                const Date& d);

    Book getBook() const;
    Patron getPatron() const;
    std::string getActivity() const;
    Date getDate() const;
};

#endif
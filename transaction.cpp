#include "transaction.h"

using namespace std;

Transaction::Transaction()
{
}

Transaction::Transaction(const Book& b,
                         const Patron& p,
                         const string& act,
                         const Date& d)
    : book(b), patron(p), activity(act), date(d)
{
}

Book Transaction::getBook() const
{
    return book;
}

Patron Transaction::getPatron() const
{
    return patron;
}

string Transaction::getActivity() const
{
    return activity;
}

Date Transaction::getDate() const
{
    return date;
}
#include "library.h"

using namespace std;

// Find book
size_t Library::findBook(const string& isbn) const
{
    for(size_t i = 0; i < books.size(); i++)
    {
        if(books[i].getISBN() == isbn)
        {
            return i;
        }
    }

    return books.size();
}

// Find patron
size_t Library::findPatron(const string& cardNumber) const
{
    for(size_t i = 0; i < patrons.size(); i++)
    {
        if(patrons[i].getCardNumber() == cardNumber)
        {
            return i;
        }
    }

    return patrons.size();
}

// Add book
void Library::addBook(const Book& book)
{
    books.push_back(book);
}

// Add patron
void Library::addPatron(const Patron& patron)
{
    patrons.push_back(patron);
}

// Check out book
Library::Status Library::checkOutBook(
    const string& isbn,
    const string& cardNumber,
    const Date& date)
{
    size_t bookIndex = findBook(isbn);
    size_t patronIndex = findPatron(cardNumber);

    if(bookIndex == books.size())
    {
        return bookNotFound;
    }

    if(patronIndex == patrons.size())
    {
        return patronNotFound;
    }

    if(patrons[patronIndex].owesFees())
    {
        return patronOwesFees;
    }

    if(books[bookIndex].isCheckedOut())
    {
        return bookAlreadyCheckedOut;
    }

    books[bookIndex].checkOut();

    transactions.push_back(Transaction(
        books[bookIndex],
        patrons[patronIndex],
        "Check Out",
        date));

    return success;
}

// Check in book
Library::Status Library::checkInBook(
    const string& isbn,
    const Date& date)
{
    size_t bookIndex = findBook(isbn);

    if(bookIndex == books.size())
    {
        return bookNotFound;
    }

    if(!books[bookIndex].isCheckedOut())
    {
        return bookNotCheckedOut;
    }

    // The borrower is the patron in the latest check-out of this book
    Patron borrower;

    for(size_t i = transactions.size(); i > 0; i--)
    {
        const Transaction& t = transactions[i - 1];

        if(t.getBook() == books[bookIndex] && t.getActivity() == "Check Out")
        {
            borrower = t.getPatron();
            break;
        }
    }

    books[bookIndex].checkIn();

    transactions.push_back(Transaction(
        books[bookIndex],
        borrower,
        "Check In",
        date));

    return success;
}

// Pay fees
Library::Status Library::payFees(
    const string& cardNumber,
    double amount)
{
    size_t patronIndex = findPatron(cardNumber);

    if(patronIndex == patrons.size())
    {
        return patronNotFound;
    }

    double owed = patrons[patronIndex].getOwedFees();

    // The payment must be positive and not more than what is owed
    if(!(amount > 0 && amount <= owed))
    {
        return invalidPayment;
    }

    patrons[patronIndex].setFees(owed - amount);

    return success;
}

// Print all transactions
void Library::printTransactions(ostream& os) const
{
    for(size_t i = 0; i < transactions.size(); i++)
    {
        const Transaction& t = transactions[i];
        Date d = t.getDate();

        os << d.getDay() << "/" << d.getMonth() << "/" << d.getYear()
           << " - " << t.getActivity()
           << " - " << t.getBook().getTitle()
           << " - " << t.getPatron().getUserName()
           << endl;
    }
}

// Patrons with fees
vector<string> Library::getPatronsWithFees() const
{
    vector<string> feePatrons;

    for(size_t i = 0; i < patrons.size(); i++)
    {
        if(patrons[i].owesFees())
        {
            feePatrons.push_back(
                patrons[i].getUserName()
            );
        }
    }

    return feePatrons;
}

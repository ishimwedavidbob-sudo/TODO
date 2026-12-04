#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "book.h"
#include "patron.h"
#include "date.h"
#include "transaction.h"
#include "library.h"

using namespace std;

// All messages are printed here, not inside Library
void report(const string& action, Library::Status status)
{
    cout << action << ": ";

    switch(status)
    {
        case Library::success:
            cout << "Success.";
            break;

        case Library::bookNotFound:
            cout << "Error: Book not found.";
            break;

        case Library::patronNotFound:
            cout << "Error: Patron not found.";
            break;

        case Library::patronOwesFees:
            cout << "Error: Patron owes library fees.";
            break;

        case Library::bookAlreadyCheckedOut:
            cout << "Error: Book already checked out.";
            break;

        case Library::bookNotCheckedOut:
            cout << "Error: Book is not checked out.";
            break;

        case Library::invalidPayment:
            cout << "Error: Invalid payment amount.";
            break;
    }

    cout << endl;
}

int main()
{
    Library lib;

    // Books
    Book b1(
        "ISBN001",
        "C++ Programming",
        "Bjarne Stroustrup",
        2013,
        Book::nonfiction);

    Book b2(
        "ISBN002",
        "Harry Potter",
        "J.K Rowling",
        2000,
        Book::fiction);

    // Patrons
    Patron p1(
        "David",
        "CARD001",
        0);

    Patron p2(
        "John",
        "CARD002",
        3000);

    // Add books
    lib.addBook(b1);
    lib.addBook(b2);

    // Add patrons
    lib.addPatron(p1);
    lib.addPatron(p2);

    // Date
    Date d1(
        6,
        11,
        2026);

    // Successful checkout (David owes nothing)
    report("David borrows C++ Programming",
           lib.checkOutBook("ISBN001", "CARD001", d1));

    // Error cases
    report("David borrows it again",
           lib.checkOutBook("ISBN001", "CARD001", d1));
    report("John borrows Harry Potter",
           lib.checkOutBook("ISBN002", "CARD002", d1));
    report("David borrows an unknown book",
           lib.checkOutBook("ISBN999", "CARD001", d1));

    // Show patrons owing fees
    vector<string> debtors =
        lib.getPatronsWithFees();

    cout << "\nPatrons Owing Fees\n";

    for(size_t i = 0; i < debtors.size(); i++)
    {
        cout << debtors[i] << endl;
    }

    cout << endl;

    // Check in, pay fees, then borrow
    Date d2(20, 11, 2026);

    report("David returns C++ Programming",
           lib.checkInBook("ISBN001", d2));
    report("John pays 3000",
           lib.payFees("CARD002", 3000));
    report("John borrows Harry Potter",
           lib.checkOutBook("ISBN002", "CARD002", d2));

    cout << "\nTransactions\n";
    lib.printTransactions(cout);

    // An impossible date is rejected
    cout << endl;

    try
    {
        Date bad(45, 13, -5);
    }
    catch(const invalid_argument& e)
    {
        cout << "Date(45, 13, -5): " << e.what() << endl;
    }

    return 0;
}

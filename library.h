#ifndef LIBRARY_H
#define LIBRARY_H

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

#include "book.h"
#include "patron.h"
#include "transaction.h"

class Library
{
public:
    // Result of a library operation
    enum Status
    {
        success,
        bookNotFound,
        patronNotFound,
        patronOwesFees,
        bookAlreadyCheckedOut,
        bookNotCheckedOut,
        invalidPayment
    };

private:
    std::vector<Book> books;
    std::vector<Patron> patrons;
    std::vector<Transaction> transactions;

    // Return the position, or the vector's size if not found
    std::size_t findBook(const std::string& isbn) const;
    std::size_t findPatron(const std::string& cardNumber) const;

public:
    void addBook(const Book& book);

    void addPatron(const Patron& patron);

    Status checkOutBook(
        const std::string& isbn,
        const std::string& cardNumber,
        const Date& date);

    Status checkInBook(
        const std::string& isbn,
        const Date& date);

    // Pay part or all of a patron's fees
    Status payFees(
        const std::string& cardNumber,
        double amount);

    void printTransactions(std::ostream& os) const;

    std::vector<std::string> getPatronsWithFees() const;
};

#endif

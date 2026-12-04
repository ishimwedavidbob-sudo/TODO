#ifndef BOOK_H
#define BOOK_H

#include <iostream>
#include <string>

class Book
{
public:
    // Genre enumeration
    enum Genre
    {
        fiction,
        nonfiction,
        periodical,
        biography,
        children
    };

private:
    std::string ISBN;
    std::string title;
    std::string author;
    int copyrightDate;
    bool checkedOut;
    Genre genre;

public:
    // Default constructor
    Book();

    // Parameterized constructor
    Book(std::string isbn,
         std::string title,
         std::string author,
         int copyrightDate,
         Genre genre);

    // Getter functions
    std::string getISBN() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    int getCopyrightDate() const;
    bool isCheckedOut() const;
    Genre getGenre() const;

    // Check out book
    void checkOut();

    // Check in book
    void checkIn();

    // Operator overloading
    bool operator==(const Book& other) const;
    bool operator!=(const Book& other) const;

    // Friend output operator
    friend std::ostream& operator<<(std::ostream& os, const Book& book);
};

#endif
#ifndef PATRON_H
#define PATRON_H

#include <string>

class Patron
{
private:
    std::string userName;
    std::string cardNumber;
    double owedFees;

public:
    // Constructors
    Patron();
    Patron(std::string name, std::string card, double fees);

    // Getters
    std::string getUserName() const;
    std::string getCardNumber() const;
    double getOwedFees() const;

    // Returns true if patron owes fees
    bool owesFees() const;

    // Setter (throws std::invalid_argument if fees are negative)
    void setFees(double fees);
};

#endif

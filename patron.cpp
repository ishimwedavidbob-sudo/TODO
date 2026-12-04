#include "patron.h"

#include <cmath>
#include <stdexcept>

using namespace std;

// Default constructor
Patron::Patron()
{
    userName = "";
    cardNumber = "";
    owedFees = 0;
}

// Parameterized constructor
Patron::Patron(string name, string card, double fees)
{
    userName = name;
    cardNumber = card;
    setFees(fees);
}

// Getters
string Patron::getUserName() const
{
    return userName;
}

string Patron::getCardNumber() const
{
    return cardNumber;
}

double Patron::getOwedFees() const
{
    return owedFees;
}

// Check fees
bool Patron::owesFees() const
{
    return owedFees > 0;
}

// Setter
void Patron::setFees(double fees)
{
    if(!(fees >= 0))
    {
        throw invalid_argument("Fees cannot be negative.");
    }

    // Round to whole cents so tiny floating-point leftovers
    // are not treated as a debt
    owedFees = floor(fees * 100 + 0.5) / 100;
}

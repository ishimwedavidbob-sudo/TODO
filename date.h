#ifndef DATE_H
#define DATE_H

class Date
{
private:
    int day;
    int month;
    int year;

public:
    Date();
    // Throws std::invalid_argument if the date is impossible
    Date(int d, int m, int y);

    int getDay() const;
    int getMonth() const;
    int getYear() const;
};

#endif
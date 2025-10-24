#pragma once

#include <iostream>
#include <exception>
#include <stdexcept>
#include <string>
#include <initializer_list>
#include <algorithm>
#include <cstring>
#include <cmath>

class Figure
{
private:
    /* data */
public:
    virtual ~Figure() = default;

    virtual std::pair<double, double> getCenter() const = 0;

    virtual void print(std::ostream& out) const = 0;
    virtual void read(std::istream& in) = 0;
    

    virtual operator double() const = 0;

    virtual Figure& operator=(const Figure& fig) = 0;
    virtual bool operator==(const Figure& fig) const = 0;

    virtual Figure* clone() const = 0;
    
};


std::istream& operator>>(std::istream& in, Figure& fig);
std::ostream& operator<<(std::ostream& out, const Figure& fig);
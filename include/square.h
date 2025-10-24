#pragma once

#include "figure.h"

class Square : public Figure
{
private:
    /*data*/
    std::pair<double, double>* peaks;

public:
    Square();
    Square(const std::initializer_list<std::pair<double, double>>& init_list);
    Square(const Square& other);
    Square(Square&& other) noexcept;
    virtual ~Square() override;

    Square& operator=(const Figure& other) override;
    Square& operator=(const Square& other);
    Square& operator=(Square&& other) noexcept;
    
    bool operator==(const Figure& other) const override;

    std::pair<double, double> getCenter() const override;
    explicit operator double() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    

    


    virtual Figure* clone() const override;
};

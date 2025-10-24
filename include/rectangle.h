#pragma once

#include "figure.h"

class Rectangle : public Figure
{
private:
    /* data */
    std::pair<double, double>* peaks;
public:
    Rectangle();
    Rectangle(const std::initializer_list<std::pair<double, double>>& init_list);
    Rectangle(const Rectangle& other);
    Rectangle(Rectangle&& other) noexcept;
    virtual ~Rectangle();

    Rectangle& operator=(const Figure& other) override;
    Rectangle& operator=(const Rectangle& other);
    Rectangle& operator=(Rectangle&& other) noexcept;
    
    bool operator==(const Figure& other) const override;

    std::pair<double, double> getCenter() const override;
    explicit operator double() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    
    virtual Figure* clone() const override;
};
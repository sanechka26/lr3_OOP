#pragma once

#include "figure.h"

class Trapezoid : public Figure
{
private:
    std::pair<double, double>* peaks;

public:
    Trapezoid();
    Trapezoid(const std::initializer_list<std::pair<double, double>>& init_list);
    Trapezoid(const Trapezoid& other);
    Trapezoid(Trapezoid&& other) noexcept;
    virtual ~Trapezoid() override;

    Trapezoid& operator=(const Figure& other) override;
    Trapezoid& operator=(const Trapezoid& other);
    Trapezoid& operator=(Trapezoid&& other) noexcept;
    
    bool operator==(const Figure& other) const override;

    std::pair<double, double> getCenter() const override;
    explicit operator double() const override;
    void print(std::ostream& out) const override;
    void read(std::istream& in) override;
    
    virtual Figure* clone() const override;
};
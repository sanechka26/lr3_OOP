#include "../include/trapezoid.h"
#include <stdexcept>
#include <cmath>

Trapezoid::Trapezoid() {
    peaks = new std::pair<double, double>[4]{{0, 0}, {0, 0}, {0, 0}, {0, 0}};
}

Trapezoid::Trapezoid(const std::initializer_list<std::pair<double, double>>& init_list) {
    if (init_list.size() != 4) {
        throw std::invalid_argument("Trapezoid must have exactly 4 vertices");
    }
    peaks = new std::pair<double, double>[4];
    int i = 0;
    for (const auto& p : init_list) {
        peaks[i++] = p;
    }
}

Trapezoid::Trapezoid(const Trapezoid& other) {
    peaks = new std::pair<double, double>[4];
    for (int i = 0; i < 4; ++i) {
        peaks[i] = other.peaks[i];
    }
}

Trapezoid::Trapezoid(Trapezoid&& other) noexcept {
    peaks = other.peaks;
    other.peaks = nullptr;
}

Trapezoid::~Trapezoid() {
    delete[] peaks;
}

Trapezoid& Trapezoid::operator=(const Figure& other) {
    if (this == &other) return *this;
    const Trapezoid* trap = dynamic_cast<const Trapezoid*>(&other);
    if (!trap) {
        throw std::invalid_argument("Cannot assign non-Trapezoid to Trapezoid");
    }
    delete[] peaks;
    peaks = new std::pair<double, double>[4];
    for (int i = 0; i < 4; ++i) {
        peaks[i] = trap->peaks[i];
    }
    return *this;
}

Trapezoid& Trapezoid::operator=(const Trapezoid& other) {
    if (this == &other) return *this;
    delete[] peaks;
    peaks = new std::pair<double, double>[4];
    for (int i = 0; i < 4; ++i) {
        peaks[i] = other.peaks[i];
    }
    return *this;
}

Trapezoid& Trapezoid::operator=(Trapezoid&& other) noexcept {
    delete[] peaks;
    peaks = other.peaks;
    other.peaks = nullptr;
    return *this;
}

bool Trapezoid::operator==(const Figure& other) const {
    const Trapezoid* trap = dynamic_cast<const Trapezoid*>(&other);
    if (!trap) return false;
    for (int i = 0; i < 4; ++i) {
        if (peaks[i] != trap->peaks[i]) return false;
    }
    return true;
}

std::pair<double, double> Trapezoid::getCenter() const {
    double cx = 0, cy = 0;
    for (int i = 0; i < 4; ++i) {
        cx += peaks[i].first;
        cy += peaks[i].second;
    }
    return {cx / 4.0, cy / 4.0};
}

Trapezoid::operator double() const {
    double area = 0.0;
    for (int i = 0; i < 4; ++i) {
        int j = (i + 1) % 4;
        area += peaks[i].first * peaks[j].second;
        area -= peaks[j].first * peaks[i].second;
    }
    return std::abs(area) / 2.0;
}

void Trapezoid::print(std::ostream& out) const {
    out << "Trapezoid with vertices:\n";
    for (int i = 0; i < 4; ++i) {
        out << i + 1 << ". (" << peaks[i].first << ", " << peaks[i].second << ")\n";
    }
}

void Trapezoid::read(std::istream& in) {
    for (int i = 0; i < 4; ++i) {
        in >> peaks[i].first >> peaks[i].second;
    }
}

Figure* Trapezoid::clone() const {
    return new Trapezoid(*this);
}
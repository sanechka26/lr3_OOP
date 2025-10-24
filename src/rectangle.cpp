#include "../include/rectangle.h"
#include <stdexcept>
#include <cmath>

Rectangle::Rectangle(){
    peaks = new std::pair<double, double>[4]{};
}


Rectangle::Rectangle(const std::initializer_list<std::pair<double, double>>& init_list) {
    if (init_list.size() != 4) {
        throw std::invalid_argument("Rectangle must have exactly 4 vertices");
    }
    peaks = new std::pair<double, double>[4];
    int i = 0;
    for (const auto& p : init_list) {
        peaks[i++] = p;
    }
}

Rectangle::Rectangle(const Rectangle& other) {
    peaks = new std::pair<double, double>[4];
    for (int i = 0; i < 4; ++i) {
        peaks[i] = other.peaks[i];
    }
}

Rectangle::Rectangle(Rectangle&& other) noexcept {
    peaks = other.peaks;
    other.peaks = nullptr;
}

Rectangle::~Rectangle() {
    delete[] peaks;
}

Rectangle& Rectangle::operator=(const Figure& other) {
    if (this == &other) return *this;
    const Rectangle* rect = dynamic_cast<const Rectangle*>(&other);
    if (!rect) {
        throw std::invalid_argument("Cannot assign non-Rectangle to Rectangle");
    }
    delete[] peaks;
    peaks = new std::pair<double, double>[4];
    for (int i = 0; i < 4; ++i) {
        peaks[i] = rect->peaks[i];
    }
    return *this;
}

Rectangle& Rectangle::operator=(const Rectangle& other) {
    if (this == &other) return *this;
    delete[] peaks;
    peaks = new std::pair<double, double>[4];
    for (int i = 0; i < 4; ++i) {
        peaks[i] = other.peaks[i];
    }
    return *this;
}

Rectangle& Rectangle::operator=(Rectangle&& other) noexcept {
    delete[] peaks;
    peaks = other.peaks;
    other.peaks = nullptr;
    return *this;
}

bool Rectangle::operator==(const Figure& other) const {
    const Rectangle* rect = dynamic_cast<const Rectangle*>(&other);
    if (!rect) return false;
    for (int i = 0; i < 4; ++i) {
        if (peaks[i] != rect->peaks[i]) return false;
    }
    return true;
}

std::pair<double, double> Rectangle::getCenter() const {
    double cx = 0, cy = 0;
    for (int i = 0; i < 4; ++i) {
        cx += peaks[i].first;
        cy += peaks[i].second;
    }
    return {cx / 4.0, cy / 4.0};
}

Rectangle::operator double() const {
    double area = 0.0;
    for (int i = 0; i < 4; ++i) {
        int j = (i + 1) % 4;
        area += peaks[i].first * peaks[j].second;
        area -= peaks[j].first * peaks[i].second;
    }
    return std::abs(area) / 2.0;
}

void Rectangle::print(std::ostream& out) const {
    out << "Rectangle with vertices:\n";
    for (int i = 0; i < 4; ++i) {
        out << i + 1 << ". (" << peaks[i].first << ", " << peaks[i].second << ")\n";
    }
}

void Rectangle::read(std::istream& in) {
    for (int i = 0; i < 4; ++i) {
        in >> peaks[i].first >> peaks[i].second;
    }
}

Figure* Rectangle::clone() const {
    return new Rectangle(*this);
}
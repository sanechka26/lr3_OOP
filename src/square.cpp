#include "../include/square.h"


Square::Square() {
    peaks = new std::pair<double, double>[4]{{0, 0}, {0, 0}, {0, 0}, {0, 0}};
}

Square::Square(const std::initializer_list<std::pair<double, double>>& init_list){
    if (init_list.size() != 4) {
        throw std::invalid_argument("Square must be have 4 peaks");
    }
    int counter = 0;
    peaks = new std::pair<double, double>[4];
    for (auto i : init_list)
    {
        peaks[counter++] = i;
    }

}

Square::Square(const Square& other){
    peaks = new std::pair<double, double>[4];
    for (int i = 0; i < 4; ++i)
    {
        peaks[i] = other.peaks[i];
    }
}

Square::Square(Square&& other) noexcept {
    peaks = other.peaks;
    other.peaks = nullptr;
}

Square::~Square(){
    delete[] peaks;
}

Square& Square::operator=(const Figure& other) {
    if (this == &other) return *this;

    const Square* sq = dynamic_cast<const Square*>(&other);
    if (!sq) {
        throw std::invalid_argument("This is not square");
    }

    delete[] peaks;
    peaks = new std::pair<double, double>[4];
    for (int i = 0; i < 4; ++i)
    {
        peaks[i] = sq->peaks[i];
    }

    return *this;
}

Square& Square::operator=(const Square& other){
    if (this == &other) return *this;
    
    delete[] peaks;
    peaks = new std::pair<double, double>[4];

    for (int i = 0; i < 4; ++i)
    {
        peaks[i].first = other.peaks[i].first;
        peaks[i].second = other.peaks[i].second;
    }
    
    return *this;
}

Square& Square::operator=(Square&& other) noexcept {
    delete[] peaks;
    peaks = other.peaks;
    other.peaks = nullptr;
    return *this;
}

bool Square::operator==(const Figure& other) const {
    const Square* sq = dynamic_cast<const Square*>(&other);
    if (!sq) return false;
    for (int i = 0; i < 4; ++i) {
        if (peaks[i] != sq->peaks[i]) return false;
    }
    return true;
}

std::pair<double, double> Square::getCenter() const {
    double cx = 0, cy = 0;

    for (int i = 0; i < 4; ++i)
    {
        cx += peaks[i].first;
        cy += peaks[i].second;
    }
    return {cx / 4, cy / 4};

}

Square::operator double() const {
    double area = 0;
    for (int i = 0; i < 4; ++i)
    {
        int j = (i + 1) % 4;
        area += peaks[i].first * peaks[j].second;
        area -= peaks[i].second * peaks[j].first;
    }
    return std::abs(area) / 2;
}

void Square::print(std::ostream& out) const {
    out << "Square with peaks:\n";
    for (int i = 0; i < 4; ++i)
    {
        out << i + 1 << ".(" << peaks[i].first << ", "<< peaks[i].second << ")\n"; 
    }
}

void Square::read(std::istream& in) {
    for (int i = 0; i < 4; ++i)
    {
        in >> peaks[i].first >> peaks[i].second;
    }
}

Figure* Square::clone() const {
    return new Square(*this);
}
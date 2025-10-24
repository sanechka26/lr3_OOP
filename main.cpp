// main.cpp
#include "../include/figure.h"
#include "../include/square.h"
#include "../include/rectangle.h"
#include "../include/trapezoid.h"
#include <iostream>
#include <vector>

// Функция по варианту 2: общая площадь
double calculateTotalArea(const std::vector<Figure*>& figures) {
    double total = 0.0;
    for (const auto* fig : figures) {
        if (fig) {
            total += static_cast<double>(*fig);
        }
    }
    return total;
}

int main() {
    std::vector<Figure*> figures;

    // Пример: добавляем фигуры
    figures.push_back(new Square({{0,0}, {2,0}, {2,2}, {0,2}}));
    figures.push_back(new Rectangle({{0,0}, {3,0}, {3,1}, {0,1}}));
    figures.push_back(new Trapezoid({{0,0}, {4,0}, {3,2}, {1,2}}));

    std::cout << "=== All figures ===\n";
    for (size_t i = 0; i < figures.size(); ++i) {
        std::cout << "Figure " << (i+1) << ":\n" << *figures[i];
        std::cout << "Area: " << static_cast<double>(*figures[i]) << "\n\n";
    }

    std::cout << "Total area: " << calculateTotalArea(figures) << "\n";

    // Очистка
    for (auto* f : figures) delete f;
    return 0;
}
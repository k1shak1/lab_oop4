#ifndef TRAPEZOID_H
#define TRAPEZOID_H

#include "figure.h"
#include <array>

template<Scalar T>
class Trapezoid : public Figure<T> {
private:
    static const size_t VERTEX_COUNT = 4;
    
public:
    Trapezoid() {
        this->vertices.reserve(VERTEX_COUNT);
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            this->vertices.push_back(std::make_unique<Point<T>>());
        }
    }
    
    Point<T> geometricCenter() const override {
        T sumX = 0, sumY = 0;
        for (const auto& vertex : this->vertices) {
            sumX += vertex->x();
            sumY += vertex->y();
        }
        return Point<T>(sumX / VERTEX_COUNT, sumY / VERTEX_COUNT);
    }
    
    double area() const override {
        T base1 = this->vertices[0]->x() - this->vertices[1]->x();
        T base2 = this->vertices[3]->x() - this->vertices[2]->x();
        T height = this->vertices[1]->y() - this->vertices[0]->y();
        
        return 0.5 * (std::abs(base1) + std::abs(base2)) * std::abs(height);
    }
    
    void read(std::istream& is) override {
        std::cout << "Введите 4 вершины трапеции (x y для каждой):\n";
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            std::cout << "Вершина " << i + 1 << ": ";
            is >> *this->vertices[i];
        }
    }
    
    void print(std::ostream& os) const override {
        os << "Трапеция вершины: ";
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            os << *this->vertices[i];
            if (i < VERTEX_COUNT - 1) os << ", ";
        }
        os << " | Центр: " << geometricCenter() << " | Площадь: " << area();
    }
    
    bool equals(const Figure<T>& other) const override {
        const Trapezoid* otherTrap = dynamic_cast<const Trapezoid*>(&other);
        if (!otherTrap) return false;
        
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            if (*this->vertices[i] != *otherTrap->vertices[i]) {
                return false;
            }
        }
        return true;
    }
};

#endif
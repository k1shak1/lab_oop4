#ifndef PENTAGON_H
#define PENTAGON_H

#include "figure.h"
#include <cmath>

template<Scalar T>
class Pentagon : public Figure<T> {
private:
    static const size_t VERTEX_COUNT = 5;
    
public:
    Pentagon() {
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
        T side = std::sqrt(std::pow(this->vertices[0]->x() - this->vertices[1]->x(), 2) +
                          std::pow(this->vertices[0]->y() - this->vertices[1]->y(), 2));
        return 0.5 * 5 * side * side * (1.0 / std::tan(M_PI / 5));
    }
    
    void read(std::istream& is) override {
        std::cout << "Введите 5 вершин пятиугольника (x y для каждой):\n";
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            std::cout << "Вершина " << i + 1 << ": ";
            is >> *this->vertices[i];
        }
    }
    
    void print(std::ostream& os) const override {
        os << "Пятиугольник вершины: ";
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            os << *this->vertices[i];
            if (i < VERTEX_COUNT - 1) os << ", ";
        }
        os << " | Центр: " << geometricCenter() << " | Площадь: " << area();
    }
    
    bool equals(const Figure<T>& other) const override {
        const Pentagon* otherPentagon = dynamic_cast<const Pentagon*>(&other);
        if (!otherPentagon) return false;
        
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            if (*this->vertices[i] != *otherPentagon->vertices[i]) {
                return false;
            }
        }
        return true;
    }
};

#endif
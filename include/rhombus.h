#ifndef RHOMBUS_H
#define RHOMBUS_H

#include "figure.h"
#include <cmath>

template<Scalar T>
class Rhombus : public Figure<T> {
private:
    static const size_t VERTEX_COUNT = 4;
    
public:
    Rhombus() {
        this->vertices.reserve(VERTEX_COUNT);
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            this->vertices.push_back(std::make_unique<Point<T>>());
        }
    }
    
    Point<T> geometricCenter() const override {
        return Point<T>((this->vertices[0]->x() + this->vertices[2]->x()) / 2,
                       (this->vertices[0]->y() + this->vertices[2]->y()) / 2);
    }
    
    double area() const override {
        T d1 = std::abs(this->vertices[0]->x() - this->vertices[2]->x());
        T d2 = std::abs(this->vertices[1]->y() - this->vertices[3]->y());
        return 0.5 * d1 * d2;
    }
    
    void read(std::istream& is) override {
        std::cout << "Введите 4 вершины ромба (x y для каждой):\n";
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            std::cout << "Вершина " << i + 1 << ": ";
            is >> *this->vertices[i];
        }
    }
    
    void print(std::ostream& os) const override {
        os << "Ромб вершины: ";
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            os << *this->vertices[i];
            if (i < VERTEX_COUNT - 1) os << ", ";
        }
        os << " | Центр: " << geometricCenter() << " | Площадь: " << area();
    }
    
    bool equals(const Figure<T>& other) const override {
        const Rhombus* otherRhombus = dynamic_cast<const Rhombus*>(&other);
        if (!otherRhombus) return false;
        
        for (size_t i = 0; i < VERTEX_COUNT; ++i) {
            if (*this->vertices[i] != *otherRhombus->vertices[i]) {
                return false;
            }
        }
        return true;
    }
};

#endif
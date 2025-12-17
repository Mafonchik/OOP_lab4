#ifndef TRAPEZOID_HPP
#define TRAPEZOID_HPP

#include "figure.hpp"
#include <memory>
#include <cmath>

template<Scalar T>
class Trapezoid : public Figure<T> {
private:
    std::unique_ptr<Point<T>> vertices[4];
    
public:
    Trapezoid() : Trapezoid(Point<T>(0, 0), Point<T>(2, 0), Point<T>(1.5, 2), Point<T>(0.5, 2)) {}
    
    Trapezoid(const Point<T>& p1, const Point<T>& p2, const Point<T>& p3, const Point<T>& p4) {
        vertices[0] = std::make_unique<Point<T>>(p1);
        vertices[1] = std::make_unique<Point<T>>(p2);
        vertices[2] = std::make_unique<Point<T>>(p3);
        vertices[3] = std::make_unique<Point<T>>(p4);
    }
    
    Trapezoid(const Trapezoid<T>& other) {
        for (int i = 0; i < 4; i++) {
            vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
        }
    }
    
    Trapezoid<T>& operator=(const Trapezoid<T>& other) {
        if (this != &other) {
            for (int i = 0; i < 4; i++) {
                vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
            }
        }
        return *this;
    }
    
    Trapezoid(Trapezoid<T>&& other) noexcept {
        for (int i = 0; i < 4; i++) {
            vertices[i] = std::move(other.vertices[i]);
        }
    }
    
    Trapezoid<T>& operator=(Trapezoid<T>&& other) noexcept {
        if (this != &other) {
            for (int i = 0; i < 4; i++) {
                vertices[i] = std::move(other.vertices[i]);
            }
        }
        return *this;
    }
    
    Point<T> getCenter() const override {
        T sumX = 0, sumY = 0;
        for (int i = 0; i < 4; i++) {
            sumX += vertices[i]->getX();
            sumY += vertices[i]->getY();
        }
        return Point<T>(sumX / 4, sumY / 4);
    }
    
    double getArea() const override {
        // Формула площади трапеции через координаты вершин
        T area = 0;
        for (int i = 0; i < 4; i++) {
            int j = (i + 1) % 4;
            area += vertices[i]->getX() * vertices[j]->getY();
            area -= vertices[j]->getX() * vertices[i]->getY();
        }
        return std::abs(static_cast<double>(area)) / 2.0;
    }
    
    void printVertices(std::ostream& os) const override {
        os << "Trapezoid vertices: ";
        for (int i = 0; i < 4; i++) {
            os << *vertices[i];
            if (i < 3) os << ", ";
        }
    }
    
    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Trapezoid<T>>(*this);
    }
};

#endif // TRAPEZOID_HPP
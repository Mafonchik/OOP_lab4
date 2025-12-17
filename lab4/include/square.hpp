#ifndef SQUARE_HPP
#define SQUARE_HPP

#include "figure.hpp"
#include <memory>

template<Scalar T>
class Square : public Figure<T> {
private:
    std::unique_ptr<Point<T>> vertices[4];
    
    void calculateVertices(T side, const Point<T>& center) {
        T half = side / 2;
        vertices[0] = std::make_unique<Point<T>>(center.getX() - half, center.getY() - half);
        vertices[1] = std::make_unique<Point<T>>(center.getX() + half, center.getY() - half);
        vertices[2] = std::make_unique<Point<T>>(center.getX() + half, center.getY() + half);
        vertices[3] = std::make_unique<Point<T>>(center.getX() - half, center.getY() + half);
    }
    
public:
    Square() : Square(1, Point<T>(0, 0)) {}
    
    Square(T side, const Point<T>& center) {
        calculateVertices(side, center);
    }
    
    Square(const Square<T>& other) {
        for (int i = 0; i < 4; i++) {
            vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
        }
    }
    
    Square<T>& operator=(const Square<T>& other) {
        if (this != &other) {
            for (int i = 0; i < 4; i++) {
                vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
            }
        }
        return *this;
    }
    
    Square(Square<T>&& other) noexcept {
        for (int i = 0; i < 4; i++) {
            vertices[i] = std::move(other.vertices[i]);
        }
    }
    
    Square<T>& operator=(Square<T>&& other) noexcept {
        if (this != &other) {
            for (int i = 0; i < 4; i++) {
                vertices[i] = std::move(other.vertices[i]);
            }
        }
        return *this;
    }
    
    Point<T> getCenter() const override {
        T centerX = (vertices[0]->getX() + vertices[2]->getX()) / 2;
        T centerY = (vertices[0]->getY() + vertices[2]->getY()) / 2;
        return Point<T>(centerX, centerY);
    }
    
    double getArea() const override {
        T side = vertices[0]->distance(*vertices[1]);
        return static_cast<double>(side * side);
    }
    
    void printVertices(std::ostream& os) const override {
        os << "Square vertices: ";
        for (int i = 0; i < 4; i++) {
            os << *vertices[i];
            if (i < 3) os << ", ";
        }
    }
    
    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Square<T>>(*this);
    }
    
    T getSide() const {
        return vertices[0]->distance(*vertices[1]);
    }
};

#endif // SQUARE_HPP
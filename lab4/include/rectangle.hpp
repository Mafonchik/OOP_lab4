#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "figure.hpp"
#include <memory>

template<Scalar T>
class Rectangle : public Figure<T> {
private:
    std::unique_ptr<Point<T>> vertices[4];
    
    void calculateVertices(T width, T height, const Point<T>& center) {
        T halfWidth = width / 2;
        T halfHeight = height / 2;
        vertices[0] = std::make_unique<Point<T>>(center.getX() - halfWidth, center.getY() - halfHeight);
        vertices[1] = std::make_unique<Point<T>>(center.getX() + halfWidth, center.getY() - halfHeight);
        vertices[2] = std::make_unique<Point<T>>(center.getX() + halfWidth, center.getY() + halfHeight);
        vertices[3] = std::make_unique<Point<T>>(center.getX() - halfWidth, center.getY() + halfHeight);
    }
    
public:
    Rectangle() : Rectangle(2, 1, Point<T>(0, 0)) {}
    
    Rectangle(T width, T height, const Point<T>& center) {
        calculateVertices(width, height, center);
    }
    
    Rectangle(const Rectangle<T>& other) {
        for (int i = 0; i < 4; i++) {
            vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
        }
    }
    
    Rectangle<T>& operator=(const Rectangle<T>& other) {
        if (this != &other) {
            for (int i = 0; i < 4; i++) {
                vertices[i] = std::make_unique<Point<T>>(*other.vertices[i]);
            }
        }
        return *this;
    }
    
    Rectangle(Rectangle<T>&& other) noexcept {
        for (int i = 0; i < 4; i++) {
            vertices[i] = std::move(other.vertices[i]);
        }
    }
    
    Rectangle<T>& operator=(Rectangle<T>&& other) noexcept {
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
        T width = vertices[0]->distance(*vertices[1]);
        T height = vertices[1]->distance(*vertices[2]);
        return static_cast<double>(width * height);
    }
    
    void printVertices(std::ostream& os) const override {
        os << "Rectangle vertices: ";
        for (int i = 0; i < 4; i++) {
            os << *vertices[i];
            if (i < 3) os << ", ";
        }
    }
    
    std::unique_ptr<Figure<T>> clone() const override {
        return std::make_unique<Rectangle<T>>(*this);
    }
    
    T getWidth() const {
        return vertices[0]->distance(*vertices[1]);
    }
    
    T getHeight() const {
        return vertices[1]->distance(*vertices[2]);
    }
};

#endif // RECTANGLE_HPP
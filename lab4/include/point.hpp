#ifndef POINT_HPP
#define POINT_HPP

#include <iostream>
#include <cmath>
#include <concepts>
#include <type_traits>

template<typename T>
concept Scalar = std::is_scalar_v<T>;

template<Scalar T>
class Point {
private:
    T x, y;
    
public:
    Point() : x(0), y(0) {}
    Point(T x, T y) : x(x), y(y) {}
    
    T getX() const { return x; }
    T getY() const { return y; }
    
    void setX(T newX) { x = newX; }
    void setY(T newY) { y = newY; }
    
    double distance(const Point<T>& other) const {
        T dx = x - other.x;
        T dy = y - other.y;
        return std::sqrt(dx*dx + dy*dy);
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Point<T>& p) {
        os << "(" << p.x << ", " << p.y << ")";
        return os;
    }
    
    bool operator==(const Point<T>& other) const {
        return x == other.x && y == other.y;
    }
    
    Point<T> operator+(const Point<T>& other) const {
        return Point<T>(x + other.x, y + other.y);
    }
    
    Point<T> operator/(T divisor) const {
        return Point<T>(x / divisor, y / divisor);
    }
};

#endif // POINT_HPP
#ifndef FIGURE_HPP
#define FIGURE_HPP

#include "point.hpp"
#include <memory>
#include <iostream>

template<Scalar T>
class Figure {
public:
    virtual ~Figure() = default;
    
    virtual Point<T> getCenter() const = 0;
    virtual double getArea() const = 0;
    virtual void printVertices(std::ostream& os) const = 0;
    virtual std::unique_ptr<Figure<T>> clone() const = 0;
    
    virtual operator double() const {
        return getArea();
    }
    
    bool operator==(const Figure<T>& other) const {
        return this->getArea() == other.getArea();
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Figure<T>& fig) {
        os << "Center: " << fig.getCenter() << ", Area: " << fig.getArea();
        return os;
    }
};

#endif // FIGURE_HPP
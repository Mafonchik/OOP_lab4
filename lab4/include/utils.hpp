#ifndef UTILS_HPP
#define UTILS_HPP

#include "array.hpp"
#include "figure.hpp"
#include "square.hpp"
#include "rectangle.hpp"
#include "trapezoid.hpp"
#include <iostream>
#include <limits>

template<Scalar T>
void printFiguresInfo(const Array<std::shared_ptr<Figure<T>>>& figures) {
    std::cout << "\n=== Figures Information ===\n";
    for (size_t i = 0; i < figures.getSize(); i++) {
        std::cout << "Figure " << i + 1 << ":\n";
        figures[i]->printVertices(std::cout);
        std::cout << "\nCenter: " << figures[i]->getCenter();
        std::cout << "\nArea: " << figures[i]->getArea() << "\n\n";
    }
}

template<Scalar T>
double calculateTotalArea(const Array<std::shared_ptr<Figure<T>>>& figures) {
    double total = 0;
    for (size_t i = 0; i < figures.getSize(); i++) {
        total += figures[i]->getArea();
    }
    return total;
}

// Функции для ввода фигур
template<Scalar T>
std::shared_ptr<Figure<T>> createSquareFromInput() {
    std::cout << "\n=== Creating Square ===\n";
    T side, centerX, centerY;
    
    std::cout << "Enter side length: ";
    while (!(std::cin >> side) || side <= 0) {
        std::cout << "Invalid input. Please enter a positive number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Enter center X coordinate: ";
    while (!(std::cin >> centerX)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Enter center Y coordinate: ";
    while (!(std::cin >> centerY)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return std::make_shared<Square<T>>(side, Point<T>(centerX, centerY));
}

template<Scalar T>
std::shared_ptr<Figure<T>> createRectangleFromInput() {
    std::cout << "\n=== Creating Rectangle ===\n";
    T width, height, centerX, centerY;
    
    std::cout << "Enter width: ";
    while (!(std::cin >> width) || width <= 0) {
        std::cout << "Invalid input. Please enter a positive number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Enter height: ";
    while (!(std::cin >> height) || height <= 0) {
        std::cout << "Invalid input. Please enter a positive number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Enter center X coordinate: ";
    while (!(std::cin >> centerX)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Enter center Y coordinate: ";
    while (!(std::cin >> centerY)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return std::make_shared<Rectangle<T>>(width, height, Point<T>(centerX, centerY));
}

template<Scalar T>
std::shared_ptr<Figure<T>> createTrapezoidFromInput() {
    std::cout << "\n=== Creating Trapezoid ===\n";
    T x1, y1, x2, y2, x3, y3, x4, y4;
    
    std::cout << "Enter 4 vertices in order (clockwise or counter-clockwise):\n";
    
    std::cout << "Vertex 1 X: ";
    while (!(std::cin >> x1)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cout << "Vertex 1 Y: ";
    while (!(std::cin >> y1)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Vertex 2 X: ";
    while (!(std::cin >> x2)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cout << "Vertex 2 Y: ";
    while (!(std::cin >> y2)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Vertex 3 X: ";
    while (!(std::cin >> x3)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cout << "Vertex 3 Y: ";
    while (!(std::cin >> y3)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    std::cout << "Vertex 4 X: ";
    while (!(std::cin >> x4)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    std::cout << "Vertex 4 Y: ";
    while (!(std::cin >> y4)) {
        std::cout << "Invalid input. Please enter a number: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    
    return std::make_shared<Trapezoid<T>>(
        Point<T>(x1, y1),
        Point<T>(x2, y2),
        Point<T>(x3, y3),
        Point<T>(x4, y4)
    );
}

template<Scalar T>
void displayMenu() {
    std::cout << "\n=== Figure Manager ===\n";
    std::cout << "1. Add Square\n";
    std::cout << "2. Add Rectangle\n";
    std::cout << "3. Add Trapezoid\n";
    std::cout << "4. Show all figures\n";
    std::cout << "5. Calculate total area\n";
    std::cout << "6. Remove figure by index\n";
    std::cout << "7. Clear all figures\n";
    std::cout << "8. Exit\n";
    std::cout << "Choose option: ";
}

#endif // UTILS_HPP
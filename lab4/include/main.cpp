#include "point.hpp"
#include "figure.hpp"
#include "square.hpp"
#include "rectangle.hpp"
#include "trapezoid.hpp"
#include "array.hpp"
#include "utils.hpp"
#include <iostream>
#include <limits>
#include <memory>

int main() {
    Array<std::shared_ptr<Figure<double>>> figures;
    int choice = 0;
    
    std::cout << "=== Geometric Figures Program ===\n";
    std::cout << "Using type: double\n\n";
    
    do {
        displayMenu<double>();
        
        while (!(std::cin >> choice) || choice < 1 || choice > 8) {
            std::cout << "Invalid choice. Please enter 1-8: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        
        switch (choice) {
            case 1: {
                // Добавить квадрат
                auto square = createSquareFromInput<double>();
                figures.push_back(square);
                std::cout << "Square added successfully!\n";
                break;
            }
            case 2: {
                // Добавить прямоугольник
                auto rectangle = createRectangleFromInput<double>();
                figures.push_back(rectangle);
                std::cout << "Rectangle added successfully!\n";
                break;
            }
            case 3: {
                // Добавить трапецию
                auto trapezoid = createTrapezoidFromInput<double>();
                figures.push_back(trapezoid);
                std::cout << "Trapezoid added successfully!\n";
                break;
            }
            case 4: {
                // Показать все фигуры
                if (figures.getSize() == 0) {
                    std::cout << "No figures in the array.\n";
                } else {
                    printFiguresInfo(figures);
                }
                break;
            }
            case 5: {
                // Вычислить общую площадь
                if (figures.getSize() == 0) {
                    std::cout << "No figures in the array.\n";
                } else {
                    double totalArea = calculateTotalArea(figures);
                    std::cout << "Total area of all figures: " << totalArea << "\n";
                }
                break;
            }
            case 6: {
                // Удалить фигуру по индексу
                if (figures.getSize() == 0) {
                    std::cout << "No figures to remove.\n";
                    break;
                }
                
                std::cout << "Current figures count: " << figures.getSize() << "\n";
                std::cout << "Enter index to remove (0 to " << figures.getSize() - 1 << "): ";
                
                size_t index;
                while (!(std::cin >> index) || index >= figures.getSize()) {
                    std::cout << "Invalid index. Please enter 0-" << figures.getSize() - 1 << ": ";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
                
                figures.erase(index);
                std::cout << "Figure at index " << index << " removed.\n";
                break;
            }
            case 7: {
                // Очистить все фигуры
                if (figures.getSize() == 0) {
                    std::cout << "Array is already empty.\n";
                } else {
                    figures.clear();
                    std::cout << "All figures removed.\n";
                }
                break;
            }
            case 8: {
                std::cout << "Exiting program...\n";
                break;
            }
        }
        
        // Очистка буфера ввода
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
    } while (choice != 8);
    
    // Демонстрация дополнительных возможностей
    std::cout << "\n=== Additional Demonstrations ===\n";
    
    // Демонстрация работы с разными типами
    std::cout << "\n1. Working with different types:\n";
    
    Array<std::shared_ptr<Figure<int>>> intFigures;
    intFigures.push_back(std::make_shared<Square<int>>(5, Point<int>(0, 0)));
    std::cout << "Integer square area: " << intFigures[0]->getArea() << "\n";
    
    Array<std::shared_ptr<Figure<float>>> floatFigures;
    floatFigures.push_back(std::make_shared<Rectangle<float>>(3.5f, 2.5f, Point<float>(1.0f, 1.0f)));
    std::cout << "Float rectangle area: " << floatFigures[0]->getArea() << "\n";
    
    // Демонстрация Array с конкретными типами
    std::cout << "\n2. Working with Array<Square<int>>:\n";
    Array<Square<int>> squaresArray;
    squaresArray.push_back(Square<int>(3, Point<int>(0, 0)));
    squaresArray.push_back(Square<int>(4, Point<int>(10, 10)));
    
    for (size_t i = 0; i < squaresArray.getSize(); i++) {
        std::cout << "Square " << i << ": side = " << squaresArray[i].getSide() 
                  << ", area = " << squaresArray[i].getArea() << "\n";
    }
    
    // Демонстрация move semantics
    std::cout << "\n3. Demonstrating move semantics:\n";
    Array<Square<int>> testArray(2);
    std::cout << "Initial capacity: " << testArray.getCapacity() << "\n";
    
    testArray.push_back(Square<int>(1, Point<int>(0, 0)));
    testArray.push_back(Square<int>(2, Point<int>(1, 1)));
    std::cout << "After 2 pushes - capacity: " << testArray.getCapacity() << "\n";
    
    testArray.push_back(Square<int>(3, Point<int>(2, 2)));
    std::cout << "After 3 pushes (reallocation) - capacity: " << testArray.getCapacity() << "\n";
    
    // Демонстрация копирования и сравнения
    std::cout << "\n4. Demonstrating copy and comparison:\n";
    auto square1 = std::make_shared<Square<double>>(5.0, Point<double>(0, 0));
    auto square2 = std::make_shared<Square<double>>(5.0, Point<double>(10, 10));
    
    std::cout << "Square1 area: " << square1->getArea() << "\n";
    std::cout << "Square2 area: " << square2->getArea() << "\n";
    
    if (square1->getArea() == square2->getArea()) {
        std::cout << "Squares have equal areas (operator== works)\n";
    }
    
    // Демонстрация приведения к double
    std::cout << "\n5. Demonstrating cast to double:\n";
    double area = static_cast<double>(*square1);
    std::cout << "Casted area: " << area << "\n";
    
    return 0;
}
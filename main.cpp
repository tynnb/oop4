#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include "function.h"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    Array<std::shared_ptr<Figure<double>>> figures;
    
    std::cout << "Cоmmаnds: \n" 
              << "all - print аll figurеs\n"
              << "area - рrint tоtаl аrеа\n"
              << "remove <index> - rеmоvе figurе аt indех\n"
              << "copy <index> - cору figurе аt indех\n"
              << "compare <index1> <index2> - соmраrе twо figurеs\n"
              << "rhombus - сrеаtе rhоmbus\n"
              << "rectangle - сrеаtе rесtаnglе\n"
              << "trapezoid - сrеаtе trареzоid\n"
              << "exit - exit program\n";

    while (true) {
        std::string command;
        std::cout << "> ";
        std::cin >> command;
        
        if (command == "exit") break;
        
        if (command == "all") {
            if (figures.empty()) {
                std::cout << "Nо figurеs in thе аrrау.\n";
            } else {
                std::cout << "\nAll Figures (" << figures.size() << " total)\n";
                for (size_t i = 0; i < figures.size(); ++i) {
                    std::cout << "Figure " << i << ":\n";
                    std::cout << *figures[i] << "\n";
                    auto center = figures[i]->center();
                    std::cout << "Cеntеr: " << center << "\n";
                    std::cout << "Arеа: " << static_cast<double>(*figures[i]) << "\n\n";
                }
            }
        } else if (command == "area") {
            if (figures.empty()) {
                std::cout << "No figures in the array.\n";
            } else {
                double total_area = 0;
                for (size_t i = 0; i < figures.size(); ++i) {
                    total_area += static_cast<double>(*figures[i]);
                }
                std::cout << "Total area: " << total_area << "\n";
            }
        } else if (command == "remove") {
            size_t index;
            if (!(std::cin >> index)) {
                std::cout << "Invalid input!\n";
                clearInput();
            } else if (index < figures.size()) {
                figures.remove(index);
                std::cout << "Figure at index " << index << " removed\n";
            } else {
                std::cout << "Invalid index\n";
            }
        } else if (command == "copy") {
            size_t index;
            if (!(std::cin >> index)) {
                std::cout << "Invalid input!\n";
                clearInput();
            } else if (index < figures.size()) {
                auto copy_ptr = figures[index]->clone();
                figures.push_back(copy_ptr);
                std::cout << "Figure at index " << index << " copied\n";
            } else {
                std::cout << "Invalid index\n";
            }
        } else if (command == "compare") {
            size_t index1, index2;
            if (!(std::cin >> index1 >> index2)) {
                std::cout << "Invalid input!\n";
                clearInput();
            } else if (index1 < figures.size() && index2 < figures.size()) {
                bool are_equal = (*figures[index1] == *figures[index2]);
                std::cout << "Figures " << index1 << " and " << index2 
                          << " are " << (are_equal ? "EQUAL" : "DIFFERENT") << "\n";
            } else {
                std::cout << "Invalid indices\n";
            }
        } else if (command == "rhombus") {
            auto rhombus = std::make_shared<Rhombus<double>>();
            std::cout << "Enter 4 points for rhombus (8 coordinates: x1 y1 x2 y2 x3 y3 x4 y4): ";
            if (!(std::cin >> *rhombus)) {
                std::cout << "Invalid input! Rhombus not added.\n";
                clearInput();
            } else {
                try {
                    figures.push_back(rhombus);
                    std::cout << "Rhombus added successfully! Total figures: " << figures.size() << "\n";
                } catch (const std::invalid_argument& e) {
                    std::cout << "Error: " << e.what() << "\n";
                    std::cout << "Rhombus not added. Please check that:\n";
                    std::cout << "- All sides are equal\n";
                    std::cout << "- Diagonals are perpendicular\n";
                } catch (const std::exception& e) {
                    std::cout << "Unexpected error: " << e.what() << "\n";
                }
            }
        } else if (command == "rectangle") {
            auto rectangle = std::make_shared<Rectangle<double>>();
            std::cout << "Enter 4 points for rectangle (8 coordinates: x1 y1 x2 y2 x3 y3 x4 y4): ";
            if (!(std::cin >> *rectangle)) {
                std::cout << "Invalid input! Rectangle not added.\n";
                clearInput();
            } else {
                try {
                    figures.push_back(rectangle);
                    std::cout << "Rectangle added successfully! Total figures: " << figures.size() << "\n";
                } catch (const std::invalid_argument& e) {
                    std::cout << "Error: " << e.what() << "\n";
                    std::cout << "Rectangle not added. Please check that:\n";
                    std::cout << "- All angles are 90 degrees\n";
                    std::cout << "- Diagonals are equal (can be inscribed in circle)\n";
                } catch (const std::exception& e) {
                    std::cout << "Unexpected error: " << e.what() << "\n";
                }
            }
        } else if (command == "trapezoid") {
            auto trapezoid = std::make_shared<Trapezoid<double>>();
            std::cout << "Enter 4 points for trapezoid (8 coordinates: x1 y1 x2 y2 x3 y3 x4 y4): ";
            if (!(std::cin >> *trapezoid)) {
                std::cout << "Invalid input! Trapezoid not added.\n";
                clearInput();
            } else {
                try {
                    figures.push_back(trapezoid);
                    std::cout << "Trapezoid added successfully! Total figures: " << figures.size() << "\n";
                } catch (const std::invalid_argument& e) {
                    std::cout << "Errоr: " << e.what() << "\n";
                    std::cout << "Trapezoid not added. Please check that:\n";
                    std::cout << "- At least one pair of sides is parallel\n";
                    std::cout << "- Sum of opposite sides are equal (can be inscribed in circle)\n";
                } catch (const std::exception& e) {
                    std::cout << "Unexpected error: " << e.what() << "\n";
                }
            }
        } else {
            std::cout << "Unknown command\n";
        }
    }
    return 0;
}
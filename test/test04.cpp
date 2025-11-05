#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include <cmath>
#include <sstream>
#include "../include/function.h"

// Вспомогательная функция для сравнения double с допуском
bool doubleEquals(double a, double b, double epsilon = 1e-9) {
    return std::abs(a - b) < epsilon;
}

// Тесты для Point
TEST(PointTest, ConstructorAndGetters) {
    Point<double> p(1.5, 2.5);
    EXPECT_DOUBLE_EQ(p.getX(), 1.5);
    EXPECT_DOUBLE_EQ(p.getY(), 2.5);
}

TEST(PointTest, EqualityOperator) {
    Point<double> p1(1.0, 2.0);
    Point<double> p2(1.0, 2.0);
    Point<double> p3(1.0, 3.0);
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

// Тесты для Rhombus
TEST(RhombusTest, ConstructorAndCoordinates) {
    Point<double> p1(0, 2), p2(2, 0), p3(0, -2), p4(-2, 0);
    Rhombus<double> rhombus(p1, p2, p3, p4);
    
    EXPECT_TRUE(rhombus.isValid());
}

TEST(RhombusTest, CenterCalculation) {
    Point<double> p1(0, 2), p2(2, 0), p3(0, -2), p4(-2, 0);
    Rhombus<double> rhombus(p1, p2, p3, p4);
    
    auto center = rhombus.center();
    EXPECT_DOUBLE_EQ(center.getX(), 0.0);
    EXPECT_DOUBLE_EQ(center.getY(), 0.0);
}

TEST(RhombusTest, AreaCalculation) {
    Point<double> p1(0, 2), p2(2, 0), p3(0, -2), p4(-2, 0);
    Rhombus<double> rhombus(p1, p2, p3, p4);
    
    double area = rhombus.area();
    // Площадь ромба: (d1 * d2) / 2 = (4 * 4) / 2 = 8
    EXPECT_NEAR(area, 8.0, 1e-9);
}

TEST(RhombusTest, OperatorDouble) {
    Point<double> p1(0, 2), p2(2, 0), p3(0, -2), p4(-2, 0);
    Rhombus<double> rhombus(p1, p2, p3, p4);
    
    double area = static_cast<double>(rhombus);
    EXPECT_NEAR(area, 8.0, 1e-9);
}

TEST(RhombusTest, CloneOperation) {
    Point<double> p1(0, 2), p2(2, 0), p3(0, -2), p4(-2, 0);
    auto rhombus = std::make_shared<Rhombus<double>>(p1, p2, p3, p4);
    
    auto cloned = rhombus->clone();
    ASSERT_NE(cloned, nullptr);
    
    EXPECT_NEAR(rhombus->area(), cloned->area(), 1e-9);
}

// Тесты для Rectangle
TEST(RectangleTest, ConstructorAndCoordinates) {
    Point<double> p1(0, 0), p2(2, 0), p3(2, 3), p4(0, 3);
    Rectangle<double> rectangle(p1, p2, p3, p4);
    
    EXPECT_TRUE(rectangle.isValid());
}

TEST(RectangleTest, CenterCalculation) {
    Point<double> p1(0, 0), p2(2, 0), p3(2, 3), p4(0, 3);
    Rectangle<double> rectangle(p1, p2, p3, p4);
    
    auto center = rectangle.center();
    EXPECT_DOUBLE_EQ(center.getX(), 1.0);
    EXPECT_DOUBLE_EQ(center.getY(), 1.5);
}

TEST(RectangleTest, AreaCalculation) {
    Point<double> p1(0, 0), p2(2, 0), p3(2, 3), p4(0, 3);
    Rectangle<double> rectangle(p1, p2, p3, p4);
    
    double area = rectangle.area();
    EXPECT_NEAR(area, 6.0, 1e-9);
}

TEST(RectangleTest, CloneOperation) {
    Point<double> p1(0, 0), p2(2, 0), p3(2, 3), p4(0, 3);
    auto rectangle = std::make_shared<Rectangle<double>>(p1, p2, p3, p4);
    
    auto cloned = rectangle->clone();
    ASSERT_NE(cloned, nullptr);
    
    EXPECT_NEAR(rectangle->area(), cloned->area(), 1e-9);
}

// Тесты для Trapezoid - ИСПРАВЛЕННЫЕ (равнобедренные трапеции)
TEST(TrapezoidTest, ConstructorAndCoordinates) {
    // Правильная равнобедренная трапеция, вписанная в круг
    // Основания: AB = 6, CD = 2, высота = 2√3, боковые стороны = 4
    Point<double> p1(0, 0), p2(6, 0), p3(4, 2*sqrt(3)), p4(2, 2*sqrt(3));
    Trapezoid<double> trapezoid(p1, p2, p3, p4);
    
    EXPECT_TRUE(trapezoid.isValid());
}

TEST(TrapezoidTest, CenterCalculation) {
    Point<double> p1(0, 0), p2(6, 0), p3(4, 2*sqrt(3)), p4(2, 2*sqrt(3));
    Trapezoid<double> trapezoid(p1, p2, p3, p4);
    
    auto center = trapezoid.center();
    EXPECT_NEAR(center.getX(), 3.0, 1e-9);
    EXPECT_NEAR(center.getY(), sqrt(3), 1e-9);
}

TEST(TrapezoidTest, AreaCalculation) {
    Point<double> p1(0, 0), p2(6, 0), p3(4, 2*sqrt(3)), p4(2, 2*sqrt(3));
    Trapezoid<double> trapezoid(p1, p2, p3, p4);
    
    double area = trapezoid.area();
    // Площадь трапеции: (a + b) * h / 2 = (6 + 2) * (2√3) / 2 = 8√3 ≈ 13.856
    EXPECT_NEAR(area, 8 * sqrt(3), 1e-9);
}

TEST(TrapezoidTest, CloneOperation) {
    Point<double> p1(0, 0), p2(4, 0), p3(3, 2), p4(1, 2);
    auto trapezoid = std::make_shared<Trapezoid<double>>(p1, p2, p3, p4);
    
    auto cloned = trapezoid->clone();
    ASSERT_NE(cloned, nullptr);
    
    EXPECT_NEAR(trapezoid->area(), cloned->area(), 1e-9);
}

// Тесты для Array
TEST(ArrayTest, DefaultConstructor) {
    Array<int> arr;
    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(arr.size(), 0);
}

TEST(ArrayTest, PushBackAndAccess) {
    Array<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 2);
    EXPECT_EQ(arr[2], 3);
}

TEST(ArrayTest, RemoveElement) {
    Array<int> arr;
    arr.push_back(1);
    arr.push_back(2);
    arr.push_back(3);
    
    arr.remove(1); // Удаляем элемент с индексом 1 (значение 2)
    
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[1], 3);
}

TEST(ArrayTest, MoveSemantics) {
    Array<int> arr1;
    arr1.push_back(1);
    arr1.push_back(2);
    
    size_t originalSize = arr1.size();
    
    // Используем конструктор перемещения
    Array<int> arr2(std::move(arr1));
    
    EXPECT_EQ(arr2.size(), originalSize);
    EXPECT_EQ(arr2[0], 1);
    EXPECT_EQ(arr2[1], 2);
}

TEST(ArrayTest, WithSharedPtr) {
    Array<std::shared_ptr<Figure<double>>> figures;
    
    Point<double> p1(0, 0), p2(1, 0), p3(1, 1), p4(0, 1);
    auto rect = std::make_shared<Rectangle<double>>(p1, p2, p3, p4);
    
    figures.push_back(rect);
    EXPECT_EQ(figures.size(), 1);
    EXPECT_NEAR(figures[0]->area(), 1.0, 1e-9);
}

// Тесты для полиморфизма Figure
TEST(FigurePolymorphismTest, PolymorphicCenter) {
    Point<double> p1(0, 2), p2(2, 0), p3(0, -2), p4(-2, 0);
    auto rhombus = std::make_shared<Rhombus<double>>(p1, p2, p3, p4);
    
    Point<double> p5(0, 0), p6(2, 0), p7(2, 3), p8(0, 3);
    auto rectangle = std::make_shared<Rectangle<double>>(p5, p6, p7, p8);
    
    Point<double> p9(0, 0), p10(4, 0), p11(3, 2), p12(1, 2);
    auto trapezoid = std::make_shared<Trapezoid<double>>(p9, p10, p11, p12);
    
    std::vector<std::shared_ptr<Figure<double>>> figures;
    figures.push_back(rhombus);
    figures.push_back(rectangle);
    figures.push_back(trapezoid);
    
    for (const auto& figure : figures) {
        auto center = figure->center();
        EXPECT_NO_THROW({
            auto x = center.getX();
            auto y = center.getY();
            EXPECT_TRUE(std::isfinite(x));
            EXPECT_TRUE(std::isfinite(y));
        });
    }
}

TEST(FigurePolymorphismTest, PolymorphicArea) {
    Point<double> p1(0, 2), p2(2, 0), p3(0, -2), p4(-2, 0);
    auto rhombus = std::make_shared<Rhombus<double>>(p1, p2, p3, p4);
    
    Point<double> p5(0, 0), p6(2, 0), p7(2, 3), p8(0, 3);
    auto rectangle = std::make_shared<Rectangle<double>>(p5, p6, p7, p8);
    
    Point<double> p9(0, 0), p10(4, 0), p11(3, 2), p12(1, 2);
    auto trapezoid = std::make_shared<Trapezoid<double>>(p9, p10, p11, p12);
    
    std::vector<std::shared_ptr<Figure<double>>> figures;
    figures.push_back(rhombus);
    figures.push_back(rectangle);
    figures.push_back(trapezoid);
    
    for (const auto& figure : figures) {
        double area = static_cast<double>(*figure);
        EXPECT_GT(area, 0.0);
    }
}

// Тесты для проверки валидности фигур
TEST(ValidationTest, ValidRhombus) {
    Point<double> p1(0, 2), p2(2, 0), p3(0, -2), p4(-2, 0);
    Rhombus<double> rhombus(p1, p2, p3, p4);
    
    EXPECT_TRUE(rhombus.isValid());
}

TEST(ValidationTest, ValidRectangle) {
    Point<double> p1(0, 0), p2(2, 0), p3(2, 1), p4(0, 1);
    Rectangle<double> rectangle(p1, p2, p3, p4);
    
    EXPECT_TRUE(rectangle.isValid());
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
#ifndef FUNCTION_H
#define FUNCTION_H

#include <iostream>
#include <cmath>
#include <concepts>
#include <memory>
#include <type_traits>
#include <stdexcept>
#include <limits>

template <class T>
concept Scalar = std::is_scalar_v<T>;

template<Scalar T>
class Point {
public:
    Point(T x = T(), T y = T()) : x(x), y(y) {}
    T getX() const { return x; }
    T getY() const { return y; }

    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        return os << "(" << p.x << ", " << p.y << ")";
    }

    friend std::istream& operator>>(std::istream& is, Point& p) {
        return is >> p.x >> p.y;
    }

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }

private:
    T x, y;
};

template<Scalar T>
class Figure {
public:
    virtual ~Figure() = default;
    
    virtual Point<T> center() const = 0;
    virtual explicit operator double() const = 0;
    virtual std::shared_ptr<Figure<T>> clone() const = 0;
    virtual bool operator==(const Figure<T>& other) const = 0;
    virtual void printVertices(std::ostream& os) const = 0;
    virtual void read(std::istream& is) = 0;
    virtual double area() const = 0;
};

template<Scalar T>
std::ostream& operator<<(std::ostream& os, const Figure<T>& fig) {
    fig.printVertices(os);
    return os;
}

template<Scalar T>
std::istream& operator>>(std::istream& is, Figure<T>& fig) {
    fig.read(is);
    return is;
}

template<class T>
class Array {
private:
    std::unique_ptr<T[]> data;
    size_t size_ = 0;
    size_t capacity_ = 0;

    void resize(size_t new_capacity) {
        std::unique_ptr<T[]> new_data(new T[new_capacity]);
        for (size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data[i]);
        }
        data = std::move(new_data);
        capacity_ = new_capacity;
    }

public:
    Array() : capacity_(10) {
        data = std::make_unique<T[]>(capacity_);
    }
    
    Array(const Array& other) : size_(other.size_), capacity_(other.capacity_) {
        data = std::make_unique<T[]>(capacity_);
        for (size_t i = 0; i < size_; ++i) {
            data[i] = other.data[i];
        }
    }
    
    Array(Array&& other) noexcept = default;
    
    Array& operator=(const Array& other) {
        if (this != &other) {
            size_ = other.size_;
            capacity_ = other.capacity_;
            data = std::make_unique<T[]>(capacity_);
            for (size_t i = 0; i < size_; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }
    
    Array& operator=(Array&& other) noexcept = default;
    
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            resize(capacity_ * 2);
        }
        data[size_++] = value;
    }
    
    void push_back(T&& value) {
        if (size_ >= capacity_) {
            resize(capacity_ * 2);
        }
        data[size_++] = std::move(value);
    }
    
    void remove(size_t index) {
        if (index < size_) {
            for (size_t i = index; i < size_ - 1; ++i) {
                data[i] = std::move(data[i + 1]);
            }
            --size_;
        }
    }
    
    T& operator[](size_t index) { return data[index]; }
    const T& operator[](size_t index) const { return data[index]; }
    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    void clear() { size_ = 0; }
};

template<Scalar T>
class Rhombus : public Figure<T> {
private:
    std::unique_ptr<Point<T>> p1, p2, p3, p4;
    Point<T> center_point;
    
    void calculateCenter();
    double polygonArea() const;

public:
    Rhombus();
    Rhombus(const Point<T>& pt1, const Point<T>& pt2, const Point<T>& pt3, const Point<T>& pt4);
    Rhombus(const Rhombus& other);
    Rhombus(Rhombus&& other) noexcept;
    Rhombus& operator=(const Rhombus& other);
    Rhombus& operator=(Rhombus&& other) noexcept;
    
    Point<T> center() const override;
    explicit operator double() const override;
    std::shared_ptr<Figure<T>> clone() const override;
    bool operator==(const Figure<T>& other) const override;
    double area() const override;
    void printVertices(std::ostream& os) const override;
    void read(std::istream& is) override;
    bool isValid() const;
};

template<Scalar T>
class Rectangle : public Figure<T> {
private:
    std::unique_ptr<Point<T>> p1, p2, p3, p4;
    Point<T> center_point;
    
    void calculateCenter();
    double polygonArea() const;

public:
    Rectangle();
    Rectangle(const Point<T>& pt1, const Point<T>& pt2, const Point<T>& pt3, const Point<T>& pt4);
    Rectangle(const Rectangle& other);
    Rectangle(Rectangle&& other) noexcept;
    Rectangle& operator=(const Rectangle& other);
    Rectangle& operator=(Rectangle&& other) noexcept;
    
    Point<T> center() const override;
    explicit operator double() const override;
    std::shared_ptr<Figure<T>> clone() const override;
    bool operator==(const Figure<T>& other) const override;
    double area() const override;
    void printVertices(std::ostream& os) const override;
    void read(std::istream& is) override;
    bool isValid() const;
};

template<Scalar T>
class Trapezoid : public Figure<T> {
private:
    std::unique_ptr<Point<T>> p1, p2, p3, p4;
    Point<T> center_point;
    
    void calculateCenter();
    double polygonArea() const;

public:
    Trapezoid();
    Trapezoid(const Point<T>& pt1, const Point<T>& pt2, const Point<T>& pt3, const Point<T>& pt4);
    Trapezoid(const Trapezoid& other);
    Trapezoid(Trapezoid&& other) noexcept;
    Trapezoid& operator=(const Trapezoid& other);
    Trapezoid& operator=(Trapezoid&& other) noexcept;
    
    Point<T> center() const override;
    explicit operator double() const override;
    std::shared_ptr<Figure<T>> clone() const override;
    bool operator==(const Figure<T>& other) const override;
    double area() const override;
    void printVertices(std::ostream& os) const override;
    void read(std::istream& is) override;
    bool isValid() const;
};

void printMenu();

#endif
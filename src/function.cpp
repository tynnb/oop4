#include "../include/function.h"

template<Scalar T>
double distance(const Point<T>& a, const Point<T>& b) {
    return std::sqrt(std::pow(a.getX() - b.getX(), 2) + std::pow(a.getY() - b.getY(), 2));
}

template<Scalar T>
bool areParallel(const Point<T>& a, const Point<T>& b, const Point<T>& c, const Point<T>& d) {
    T vec1_x = b.getX() - a.getX();
    T vec1_y = b.getY() - a.getY();
    T vec2_x = d.getX() - c.getX();
    T vec2_y = d.getY() - c.getY();
    return std::abs(vec1_x * vec2_y - vec1_y * vec2_x) < 1e-9;
}

template<Scalar T>
Rhombus<T>::Rhombus() : 
    p1(std::make_unique<Point<T>>()), p2(std::make_unique<Point<T>>()), p3(std::make_unique<Point<T>>()), p4(std::make_unique<Point<T>>())
{
    calculateCenter();
}

template<Scalar T>
Rhombus<T>::Rhombus(const Point<T>& pt1, const Point<T>& pt2, const Point<T>& pt3, const Point<T>& pt4) :
    p1(std::make_unique<Point<T>>(pt1)), p2(std::make_unique<Point<T>>(pt2)), p3(std::make_unique<Point<T>>(pt3)), p4(std::make_unique<Point<T>>(pt4))
{
    calculateCenter();
}

template<Scalar T>
Rhombus<T>::Rhombus(const Rhombus& other) :
    p1(std::make_unique<Point<T>>(*other.p1)), p2(std::make_unique<Point<T>>(*other.p2)), p3(std::make_unique<Point<T>>(*other.p3)), p4(std::make_unique<Point<T>>(*other.p4))
{
    calculateCenter();
}

template<Scalar T>
Rhombus<T>::Rhombus(Rhombus&& other) noexcept :
    p1(std::move(other.p1)), p2(std::move(other.p2)), p3(std::move(other.p3)), p4(std::move(other.p4))
{
    calculateCenter();
}

template<Scalar T>
Rhombus<T>& Rhombus<T>::operator=(const Rhombus& other) {
    if (this != &other) {
        p1 = std::make_unique<Point<T>>(*other.p1);
        p2 = std::make_unique<Point<T>>(*other.p2);
        p3 = std::make_unique<Point<T>>(*other.p3);
        p4 = std::make_unique<Point<T>>(*other.p4);
        calculateCenter();
    }
    return *this;
}

template<Scalar T>
Rhombus<T>& Rhombus<T>::operator=(Rhombus&& other) noexcept {
    if (this != &other) {
        p1 = std::move(other.p1);
        p2 = std::move(other.p2);
        p3 = std::move(other.p3);
        p4 = std::move(other.p4);
        calculateCenter();
    }
    return *this;
}

template<Scalar T>
void Rhombus<T>::calculateCenter() {
    T center_x = (p1->getX() + p2->getX() + p3->getX() + p4->getX()) / 4;
    T center_y = (p1->getY() + p2->getY() + p3->getY() + p4->getY()) / 4;
    center_point = Point<T>(center_x, center_y);
}

template<Scalar T>
double Rhombus<T>::polygonArea() const {
    double area = std::abs((p1->getX() * p2->getY() + p2->getX() * p3->getY() + p3->getX() * p4->getY() + p4->getX() * p1->getY()) -
        (p1->getY() * p2->getX() + p2->getY() * p3->getX() + p3->getY() * p4->getX() + p4->getY() * p1->getX())) / 2.0;
    return area;
}

template<Scalar T>
bool Rhombus<T>::isValid() const {
    double side1 = distance(*p1, *p2);
    double side2 = distance(*p2, *p3);
    double side3 = distance(*p3, *p4);
    double side4 = distance(*p4, *p1);
    bool equalSides = std::abs(side1 - side2) < 1e-9 && std::abs(side2 - side3) < 1e-9 && std::abs(side3 - side4) < 1e-9;
    
    T diag1_vec_x = p3->getX() - p1->getX();
    T diag1_vec_y = p3->getY() - p1->getY();
    T diag2_vec_x = p4->getX() - p2->getX();
    T diag2_vec_y = p4->getY() - p2->getY();
    bool perpendicular = std::abs(diag1_vec_x * diag2_vec_x + diag1_vec_y * diag2_vec_y) < 1e-9;
    return equalSides && perpendicular;
}

template<Scalar T>
Point<T> Rhombus<T>::center() const { 
    return center_point; 
}

template<Scalar T>
Rhombus<T>::operator double() const { 
    return area(); 
}

template<Scalar T>
std::shared_ptr<Figure<T>> Rhombus<T>::clone() const {
    return std::make_shared<Rhombus<T>>(*p1, *p2, *p3, *p4);
}

template<Scalar T>
bool Rhombus<T>::operator==(const Figure<T>& other) const {
    if (auto rhombus = dynamic_cast<const Rhombus<T>*>(&other)) {
        return *p1 == *rhombus->p1 && *p2 == *rhombus->p2 && *p3 == *rhombus->p3 && *p4 == *rhombus->p4;
    }
    return false;
}

template<Scalar T>
double Rhombus<T>::area() const {
    return polygonArea();
}

template<Scalar T>
void Rhombus<T>::printVertices(std::ostream& os) const {
    os << "Rhоmbus vеrtiсеs: " << *p1 << ", " << *p2 << ", " << *p3 << ", " << *p4;
}

template<Scalar T>
void Rhombus<T>::read(std::istream& is) {
    Point<T> points[4];
    for (int i = 0; i < 4; ++i) {
        is >> points[i];
    }
    p1 = std::make_unique<Point<T>>(points[0]);
    p2 = std::make_unique<Point<T>>(points[1]);
    p3 = std::make_unique<Point<T>>(points[2]);
    p4 = std::make_unique<Point<T>>(points[3]);
    calculateCenter();
    if (!isValid()) {
        throw std::invalid_argument("Invаlid rhоmbus: роints dо nоt fоrm а vаlid rhоmbus");
    }
}

template<Scalar T>
Rectangle<T>::Rectangle() : 
    p1(std::make_unique<Point<T>>()), p2(std::make_unique<Point<T>>()), p3(std::make_unique<Point<T>>()), p4(std::make_unique<Point<T>>())
{
    calculateCenter();
}

template<Scalar T>
Rectangle<T>::Rectangle(const Point<T>& pt1, const Point<T>& pt2, const Point<T>& pt3, const Point<T>& pt4) :
    p1(std::make_unique<Point<T>>(pt1)), p2(std::make_unique<Point<T>>(pt2)), p3(std::make_unique<Point<T>>(pt3)), p4(std::make_unique<Point<T>>(pt4))
{
    calculateCenter();
}

template<Scalar T>
Rectangle<T>::Rectangle(const Rectangle& other) :
    p1(std::make_unique<Point<T>>(*other.p1)), p2(std::make_unique<Point<T>>(*other.p2)), p3(std::make_unique<Point<T>>(*other.p3)), p4(std::make_unique<Point<T>>(*other.p4))
{
    calculateCenter();
}

template<Scalar T>
Rectangle<T>::Rectangle(Rectangle&& other) noexcept :
    p1(std::move(other.p1)), p2(std::move(other.p2)), p3(std::move(other.p3)), p4(std::move(other.p4))
{
    calculateCenter();
}

template<Scalar T>
Rectangle<T>& Rectangle<T>::operator=(const Rectangle& other) {
    if (this != &other) {
        p1 = std::make_unique<Point<T>>(*other.p1);
        p2 = std::make_unique<Point<T>>(*other.p2);
        p3 = std::make_unique<Point<T>>(*other.p3);
        p4 = std::make_unique<Point<T>>(*other.p4);
        calculateCenter();
    }
    return *this;
}

template<Scalar T>
Rectangle<T>& Rectangle<T>::operator=(Rectangle&& other) noexcept {
    if (this != &other) {
        p1 = std::move(other.p1);
        p2 = std::move(other.p2);
        p3 = std::move(other.p3);
        p4 = std::move(other.p4);
        calculateCenter();
    }
    return *this;
}

template<Scalar T>
void Rectangle<T>::calculateCenter() {
    T center_x = (p1->getX() + p2->getX() + p3->getX() + p4->getX()) / 4;
    T center_y = (p1->getY() + p2->getY() + p3->getY() + p4->getY()) / 4;
    center_point = Point<T>(center_x, center_y);
}

template<Scalar T>
double Rectangle<T>::polygonArea() const {
    double area = std::abs((p1->getX() * p2->getY() + p2->getX() * p3->getY() + p3->getX() * p4->getY() + p4->getX() * p1->getY()) -
        (p1->getY() * p2->getX() + p2->getY() * p3->getX() + p3->getY() * p4->getX() + p4->getY() * p1->getX())) / 2.0;
    return area;
}

template<Scalar T>
bool Rectangle<T>::isValid() const {
    T vec1_x = p2->getX() - p1->getX();
    T vec1_y = p2->getY() - p1->getY();
    T vec2_x = p3->getX() - p2->getX();
    T vec2_y = p3->getY() - p2->getY();
    bool rightAngle = std::abs(vec1_x * vec2_x + vec1_y * vec2_y) < 1e-9;

    double diag1 = distance(*p1, *p3);
    double diag2 = distance(*p2, *p4);
    bool equalDiagonals = std::abs(diag1 - diag2) < 1e-9;
    return rightAngle && equalDiagonals;
}

template<Scalar T>
Point<T> Rectangle<T>::center() const { 
    return center_point; 
}

template<Scalar T>
Rectangle<T>::operator double() const { 
    return area(); 
}

template<Scalar T>
std::shared_ptr<Figure<T>> Rectangle<T>::clone() const {
    return std::make_shared<Rectangle<T>>(*p1, *p2, *p3, *p4);
}

template<Scalar T>
bool Rectangle<T>::operator==(const Figure<T>& other) const {
    if (auto rect = dynamic_cast<const Rectangle<T>*>(&other)) {
        return *p1 == *rect->p1 && *p2 == *rect->p2 && *p3 == *rect->p3 && *p4 == *rect->p4;
    }
    return false;
}

template<Scalar T>
double Rectangle<T>::area() const {
    return polygonArea();
}

template<Scalar T>
void Rectangle<T>::printVertices(std::ostream& os) const {
    os << "Rectangle vertices: " << *p1 << ", " << *p2 << ", " << *p3 << ", " << *p4;
}

template<Scalar T>
void Rectangle<T>::read(std::istream& is) {
    Point<T> points[4];
    for (int i = 0; i < 4; ++i) {
        is >> points[i];
    }
    p1 = std::make_unique<Point<T>>(points[0]);
    p2 = std::make_unique<Point<T>>(points[1]);
    p3 = std::make_unique<Point<T>>(points[2]);
    p4 = std::make_unique<Point<T>>(points[3]);
    calculateCenter();
    if (!isValid()) {
        throw std::invalid_argument("Invаlid rесtаnglе: роints dо nоt fоrm а vаlid rесtаnglе");
    }
}

template<Scalar T>
Trapezoid<T>::Trapezoid() : 
    p1(std::make_unique<Point<T>>()), p2(std::make_unique<Point<T>>()), p3(std::make_unique<Point<T>>()), p4(std::make_unique<Point<T>>())
{
    calculateCenter();
}

template<Scalar T>
Trapezoid<T>::Trapezoid(const Point<T>& pt1, const Point<T>& pt2, const Point<T>& pt3, const Point<T>& pt4) :
    p1(std::make_unique<Point<T>>(pt1)), p2(std::make_unique<Point<T>>(pt2)), p3(std::make_unique<Point<T>>(pt3)), p4(std::make_unique<Point<T>>(pt4))
{
    calculateCenter();
}

template<Scalar T>
Trapezoid<T>::Trapezoid(const Trapezoid& other) :
    p1(std::make_unique<Point<T>>(*other.p1)), p2(std::make_unique<Point<T>>(*other.p2)), p3(std::make_unique<Point<T>>(*other.p3)), p4(std::make_unique<Point<T>>(*other.p4))
{
    calculateCenter();
}

template<Scalar T>
Trapezoid<T>::Trapezoid(Trapezoid&& other) noexcept :
    p1(std::move(other.p1)), p2(std::move(other.p2)), p3(std::move(other.p3)), p4(std::move(other.p4))
{
    calculateCenter();
}

template<Scalar T>
Trapezoid<T>& Trapezoid<T>::operator=(const Trapezoid& other) {
    if (this != &other) {
        p1 = std::make_unique<Point<T>>(*other.p1);
        p2 = std::make_unique<Point<T>>(*other.p2);
        p3 = std::make_unique<Point<T>>(*other.p3);
        p4 = std::make_unique<Point<T>>(*other.p4);
        calculateCenter();
    }
    return *this;
}

template<Scalar T>
Trapezoid<T>& Trapezoid<T>::operator=(Trapezoid&& other) noexcept {
    if (this != &other) {
        p1 = std::move(other.p1);
        p2 = std::move(other.p2);
        p3 = std::move(other.p3);
        p4 = std::move(other.p4);
        calculateCenter();
    }
    return *this;
}

template<Scalar T>
void Trapezoid<T>::calculateCenter() {
    T center_x = (p1->getX() + p2->getX() + p3->getX() + p4->getX()) / 4;
    T center_y = (p1->getY() + p2->getY() + p3->getY() + p4->getY()) / 4;
    center_point = Point<T>(center_x, center_y);
}

template<Scalar T>
double Trapezoid<T>::polygonArea() const {
    double area = std::abs((p1->getX() * p2->getY() + p2->getX() * p3->getY() + p3->getX() * p4->getY() + p4->getX() * p1->getY()) -
        (p1->getY() * p2->getX() + p2->getY() * p3->getX() + p3->getY() * p4->getX() + p4->getY() * p1->getX())) / 2.0;
    return area;
}

template<Scalar T>
bool Trapezoid<T>::isValid() const {
    bool isTrapezoid = areParallel(*p1, *p2, *p3, *p4) || areParallel(*p2, *p3, *p4, *p1);
    double ab = distance(*p1, *p2);
    double bc = distance(*p2, *p3);
    double cd = distance(*p3, *p4);
    double da = distance(*p4, *p1);
    bool canInscribe = std::abs((ab + cd) - (bc + da)) < 1e-9;
    return isTrapezoid && canInscribe;
}

template<Scalar T>
Point<T> Trapezoid<T>::center() const { 
    return center_point; 
}

template<Scalar T>
Trapezoid<T>::operator double() const { 
    return area(); 
}

template<Scalar T>
std::shared_ptr<Figure<T>> Trapezoid<T>::clone() const {
    return std::make_shared<Trapezoid<T>>(*p1, *p2, *p3, *p4);
}

template<Scalar T>
bool Trapezoid<T>::operator==(const Figure<T>& other) const {
    if (auto trap = dynamic_cast<const Trapezoid<T>*>(&other)) {
        return *p1 == *trap->p1 && *p2 == *trap->p2 && *p3 == *trap->p3 && *p4 == *trap->p4;
    }
    return false;
}

template<Scalar T>
double Trapezoid<T>::area() const {
    return polygonArea();
}

template<Scalar T>
void Trapezoid<T>::printVertices(std::ostream& os) const {
    os << "Trареzоid vеrtiсеs: " << *p1 << ", " << *p2 << ", " << *p3 << ", " << *p4;
}

template<Scalar T>
void Trapezoid<T>::read(std::istream& is) {
    Point<T> points[4];
    for (int i = 0; i < 4; ++i) {
        is >> points[i];
    }
    p1 = std::make_unique<Point<T>>(points[0]);
    p2 = std::make_unique<Point<T>>(points[1]);
    p3 = std::make_unique<Point<T>>(points[2]);
    p4 = std::make_unique<Point<T>>(points[3]);
    calculateCenter();
    if (!isValid()) {
        throw std::invalid_argument("Invаlid trареzоid: роints dо nоt fоrm а vаlid trареzоid");
    }
}

template class Point<double>;
template class Point<int>;
template class Point<float>;
template class Array<std::shared_ptr<Figure<double>>>;
template class Array<Figure<double>*>;
template class Array<Rhombus<double>>;
template class Rhombus<double>;
template class Rectangle<double>;
template class Trapezoid<double>;
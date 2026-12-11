#include <iostream>
#include <string>
#include <stdexcept>

class ShapeError : public std::domain_error {
public:
    explicit ShapeError(const std::string& msg) : std::domain_error(msg) {}
};

class Shape {
public:
    virtual ~Shape() = default;
    virtual void print() const = 0;
};

class Triangle : public Shape {
protected:
    double a, b, c;
    double A, B, C;
public:
    Triangle(double a, double b, double c, double A, double B, double C)
        : a(a), b(b), c(c), A(A), B(B), C(C) {
        if (A + B + C != 180)
            throw ShapeError("сумма углов не равна 180");
    }
    void print() const override {
        std::cout << "Треугольник (стороны " << a << ", " << b << ", " << c
                  << "; углы " << A << ", " << B << ", " << C << ") создан" << std::endl;
    }
};

class RightTriangle : public Triangle {
public:
    RightTriangle(double a, double b, double c, double A, double B, double C)
        : Triangle(a, b, c, A, B, C) {
        if (C != 90)
            throw ShapeError("угол C не равен 90");
    }
    void print() const override {
        std::cout << "Прямоугольный треугольник (стороны " << a << ", " << b << ", " << c
                  << "; углы " << A << ", " << B << ", " << C << ") создан" << std::endl;
    }
};

class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle(double a, double b, double c, double A, double B, double C)
        : Triangle(a, b, c, A, B, C) {
        if (a != c || A != C)
            throw ShapeError("стороны a и c или углы A и C не равны");
    }
    void print() const override {
        std::cout << "Равнобедренный треугольник (стороны " << a << ", " << b << ", " << c
                  << "; углы " << A << ", " << B << ", " << C << ") создан" << std::endl;
    }
};

class EquilateralTriangle : public Triangle {
public:
    EquilateralTriangle(double a, double b, double c, double A, double B, double C)
        : Triangle(a, b, c, A, B, C) {
        if (a != b || b != c || A != 60 || B != 60 || C != 60)
            throw ShapeError("не все стороны равны или не все углы равны 60");
    }
    void print() const override {
        std::cout << "Равносторонний треугольник (стороны " << a << ", " << b << ", " << c
                  << "; углы " << A << ", " << B << ", " << C << ") создан" << std::endl;
    }
};

class Quadrilateral : public Shape {
protected:
    double a, b, c, d;
    double A, B, C, D;
public:
    Quadrilateral(double a, double b, double c, double d, double A, double B, double C, double D)
        : a(a), b(b), c(c), d(d), A(A), B(B), C(C), D(D) {
        if (A + B + C + D != 360)
            throw ShapeError("сумма углов не равна 360");
    }
    void print() const override {
        std::cout << "Четырёхугольник (стороны " << a << ", " << b << ", " << c << ", " << d
                  << "; углы " << A << ", " << B << ", " << C << ", " << D << ") создан" << std::endl;
    }
};

class Rectangle : public Quadrilateral {
public:
    Rectangle(double a, double b, double c, double d, double A, double B, double C, double D)
        : Quadrilateral(a, b, c, d, A, B, C, D) {
        if (a != c || b != d || A != 90 || B != 90 || C != 90 || D != 90)
            throw ShapeError("стороны a,c и b,d не попарно равны или не все углы равны 90");
    }
    void print() const override {
        std::cout << "Прямоугольник (стороны " << a << ", " << b << ", " << c << ", " << d
                  << "; углы " << A << ", " << B << ", " << C << ", " << D << ") создан" << std::endl;
    }
};

class Square : public Rectangle {
public:
    Square(double a, double b, double c, double d, double A, double B, double C, double D)
        : Rectangle(a, b, c, d, A, B, C, D) {
        if (a != b || b != c || c != d)
            throw ShapeError("не все стороны равны");
    }
    void print() const override {
        std::cout << "Квадрат (стороны " << a << ", " << b << ", " << c << ", " << d
                  << "; углы " << A << ", " << B << ", " << C << ", " << D << ") создан" << std::endl;
    }
};

class Parallelogram : public Quadrilateral {
public:
    Parallelogram(double a, double b, double c, double d, double A, double B, double C, double D)
        : Quadrilateral(a, b, c, d, A, B, C, D) {
        if (a != c || b != d || A != C || B != D)
            throw ShapeError("стороны a,c и b,d не попарно равны или углы A,C и B,D не попарно равны");
    }
    void print() const override {
        std::cout << "Параллелограмм (стороны " << a << ", " << b << ", " << c << ", " << d
                  << "; углы " << A << ", " << B << ", " << C << ", " << D << ") создан" << std::endl;
    }
};

class Rhombus : public Parallelogram {
public:
    Rhombus(double a, double b, double c, double d, double A, double B, double C, double D)
        : Parallelogram(a, b, c, d, A, B, C, D) {
        if (a != b || b != c || c != d)
            throw ShapeError("не все стороны равны");
    }
    void print() const override {
        std::cout << "Ромб (стороны " << a << ", " << b << ", " << c << ", " << d
                  << "; углы " << A << ", " << B << ", " << C << ", " << D << ") создан" << std::endl;
    }
};

int main() {
    try {
        RightTriangle rt(3, 4, 5, 30, 60, 90);
        rt.print();
    } catch (const ShapeError& e) {
        std::cout << "Ошибка создания фигуры. Причина: " << e.what() << std::endl;
    }

    try {
        Triangle t(3, 4, 5, 30, 60, 100);
        t.print();
    } catch (const ShapeError& e) {
        std::cout << "Ошибка создания фигуры. Причина: " << e.what() << std::endl;
    }

    try {
        Square sq(5, 5, 5, 5, 90, 90, 90, 90);
        sq.print();
    } catch (const ShapeError& e) {
        std::cout << "Ошибка создания фигуры. Причина: " << e.what() << std::endl;
    }

    try {
        Rectangle r(3, 4, 3, 5, 90, 90, 90, 90);
        r.print();
    } catch (const ShapeError& e) {
        std::cout << "Ошибка создания фигуры. Причина: " << e.what() << std::endl;
    }

    try {
        Rhombus rh(4, 4, 4, 4, 60, 120, 60, 120);
        rh.print();
    } catch (const ShapeError& e) {
        std::cout << "Ошибка создания фигуры. Причина: " << e.what() << std::endl;
    }

    try {
        EquilateralTriangle et(5, 5, 5, 60, 60, 70);
        et.print();
    } catch (const ShapeError& e) {
        std::cout << "Ошибка создания фигуры. Причина: " << e.what() << std::endl;
    }

    return 0;
}
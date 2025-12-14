#include <iostream>
#include <iomanip>
#include <cmath>
#include <locale.h>

using namespace std;

//  Класс Vector (1D)
class Vector {
    int n;
    double* data;
public:
    explicit Vector(int n_) : n(n_) {
        data = new double[n];
        for (int i = 0; i < n; ++i) data[i] = 0.0;
    }

    ~Vector() {
        delete[] data;
    }

    int size() const { return n; }

    // оператор индексации
    double& operator[](int i) { return data[i]; }
    const double& operator[](int i) const { return data[i]; }

    // префиксный инкремент ++v
    Vector& operator++() {
        for (int i = 0; i < n; ++i) ++data[i];
        return *this;
    }

    // постфиксный инкремент v++
    Vector operator++(int) {
        Vector tmp(*this);
        ++(*this);
        return tmp;
    }

    // префиксный декремент --v
    Vector& operator--() {
        for (int i = 0; i < n; ++i) --data[i];
        return *this;
    }

    // постфиксный декремент v--
    Vector operator--(int) {
        Vector tmp(*this);
        --(*this);
        return tmp;
    }

    void print() const {
        cout << "1D массив:\n";
        cout << fixed << setprecision(4);
        cout << "[ ";
        for (int i = 0; i < n; ++i) {
            cout << data[i];
            if (i < n - 1) cout << " ";
        }
        cout << " ]\n\n";
    }
};

//  Класс Matrix (2D)
class Matrix {
    int rows, cols;
    double** data;
public:
    Matrix(int r, int c) : rows(r), cols(c) {
        data = new double* [rows];
        for (int i = 0; i < rows; ++i) {
            data[i] = new double[cols];
            for (int j = 0; j < cols; ++j) data[i][j] = 0.0;
        }
    }

    ~Matrix() {
        for (int i = 0; i < rows; ++i)
            delete[] data[i];
        delete[] data;
    }

    int getRows() const { return rows; }
    int getCols() const { return cols; }

    // доступ к элементу (константный)
    double at(int i, int j) const {
        return data[i][j];
    }

    // установка элемента
    void setAt(int i, int j, double val) {
        data[i][j] = val;
    }

    // префиксный инкремент ++m
    Matrix& operator++() {
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                ++data[i][j];
        return *this;
    }

    // постфиксный инкремент m++
    Matrix operator++(int) {
        Matrix tmp(*this);
        ++(*this);
        return tmp;
    }

    // префиксный декремент --m
    Matrix& operator--() {
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                --data[i][j];
        return *this;
    }

    // постфиксный декремент m--
    Matrix operator--(int) {
        Matrix tmp(*this);
        --(*this);
        return tmp;
    }

    // инициализация по формуле x[i][j] = sqrt(i + j + 1)
    void initSqrt() {
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                data[i][j] = sqrt(i + j + 1.0);
    }

    void print() const {
        cout << "2D массив:\n";
        cout << fixed << setprecision(2);
        cout << "[ ";
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                cout << data[i][j];
                if (!(i == rows - 1 && j == cols - 1))
                    cout << " ";
            }
        }
        cout << " ]\n\n";
    }

    // преобразование 2D -> 1D (справа налево и сверху вниз)
    void toVectorRightLeftTopDown(Vector& v) const {
        int k = 0;
        for (int i = 0; i < rows; ++i) {          // сверху вниз
            for (int j = cols - 1; j >= 0; --j) { // справа налево
                v[k++] = data[i][j];
            }
        }
    }

    // конструктор копирования (нужен из-за динамики)
    Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
        data = new double* [rows];
        for (int i = 0; i < rows; ++i) {
            data[i] = new double[cols];
            for (int j = 0; j < cols; ++j)
                data[i][j] = other.data[i][j];
        }
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    const int rows = 4;
    const int cols = 4;
    const int n1D = rows * cols;

    Matrix m(rows, cols);
    m.initSqrt();
    m.print();

    Vector v(n1D);
    m.toVectorRightLeftTopDown(v);
    v.print();
    ++m;   // увеличим все элементы матрицы на 1
    --v;   // уменьшим все элементы вектора на 1

    return 0;
}

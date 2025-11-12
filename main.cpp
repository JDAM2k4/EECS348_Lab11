#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

class Matrix {
private:
    int size;
    int** data;

public:
    // --- Constructors & Destructor ---
    Matrix(int n = 0) : size(n) {
        if (n > 0) {
            data = new int*[size];
            for (int i = 0; i < size; i++)
                data[i] = new int[size];
        } else {
            data = nullptr;
        }
    }

    Matrix(const Matrix& other) {
        size = other.size;
        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++)
                data[i][j] = other.data[i][j];
        }
    }

    ~Matrix() {
        for (int i = 0; i < size; i++)
            delete[] data[i];
        delete[] data;
    }

    // --- Assignment Operator ---
    Matrix& operator=(const Matrix& other) {
        if (this == &other) return *this;

        for (int i = 0; i < size; i++)
            delete[] data[i];
        delete[] data;

        size = other.size;
        data = new int*[size];
        for (int i = 0; i < size; i++) {
            data[i] = new int[size];
            for (int j = 0; j < size; j++)
                data[i][j] = other.data[i][j];
        }
        return *this;
    }

    // --- Read matrix from file stream ---
    void readFromFile(ifstream& fin) {
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                fin >> data[i][j];
    }

    // --- Display matrix neatly ---
    void display(const string& name = "") const {
        if (!name.empty()) cout << name << ":\n";
        for (int i = 0; i < size; i++) {
            for (int j = 0; j < size; j++)
                cout << setw(4) << data[i][j];
            cout << endl;
        }
        cout << endl;
    }

    // --- Operator overloading: addition ---
    Matrix operator+(const Matrix& other) const {
        Matrix result(size);
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++)
                result.data[i][j] = data[i][j] + other.data[i][j];
        return result;
    }

    // --- Operator overloading: multiplication ---
    Matrix operator*(const Matrix& other) const {
        Matrix result(size);
        for (int i = 0; i < size; i++)
            for (int j = 0; j < size; j++) {
                result.data[i][j] = 0;
                for (int k = 0; k < size; k++)
                    result.data[i][j] += data[i][k] * other.data[k][j];
            }
        return result;
    }

    // --- Diagonal sums ---
    void diagonalSums() const {
        int mainSum = 0, secondarySum = 0;
        for (int i = 0; i < size; i++) {
            mainSum += data[i][i];
            secondarySum += data[i][size - 1 - i];
        }
        cout << "Main diagonal sum = " << mainSum << endl;
        cout << "Secondary diagonal sum = " << secondarySum << endl << endl;
    }

    // --- Swap rows (pass by value, so original not modified) ---
    static void swapRows(Matrix m, int r1 = 0, int r2 = 1) {
        if (r1 < 0 || r2 < 0 || r1 >= m.size || r2 >= m.size) {
            cout << "Invalid row indices.\n";
            return;
        }
        for (int j = 0; j < m.size; j++)
            swap(m.data[r1][j], m.data[r2][j]);
        cout << "After swapping rows " << r1 << " and " << r2 << ":\n";
        m.display();
    }

    // --- Swap columns ---
    static void swapCols(Matrix m, int c1 = 0, int c2 = 1) {
        if (c1 < 0 || c2 < 0 || c1 >= m.size || c2 >= m.size) {
            cout << "Invalid column indices.\n";
            return;
        }
        for (int i = 0; i < m.size; i++)
            swap(m.data[i][c1], m.data[i][c2]);
        cout << "After swapping columns " << c1 << " and " << c2 << ":\n";
        m.display();
    }

    // --- Update an element ---
    static void update(Matrix m, int row = 0, int col = 0, int value = 100) {
        if (row < 0 || col < 0 || row >= m.size || col >= m.size) {
            cout << "Invalid indices.\n";
            return;
        }
        m.data[row][col] = value;
        cout << "After updating (" << row << "," << col << ") = " << value << ":\n";
        m.display();
    }
};

// --- Main Program ---
int main() {
    string filename;
    cout << "Enter input filename: ";
    cin >> filename;

    ifstream fin(filename);
    if (!fin) {
        cerr << "Error: cannot open file.\n";
        return 1;
    }

    int n;
    fin >> n;

    Matrix A(n), B(n);
    A.readFromFile(fin);
    B.readFromFile(fin);

    cout << "\n--- Matrices Read from File ---\n";
    A.display("Matrix A");
    B.display("Matrix B");

    cout << "--- Matrix Addition ---\n";
    Matrix C = A + B;
    C.display("A + B");

    cout << "--- Matrix Multiplication ---\n";
    Matrix D = A * B;
    D.display("A * B");

    cout << "--- Diagonal Sums for Matrix A ---\n";
    A.diagonalSums();

    cout << "--- Swap Rows (A, rows 0 & 1) ---\n";
    Matrix::swapRows(A);

    cout << "--- Swap Columns (B, cols 0 & 1) ---\n";
    Matrix::swapCols(B);

    cout << "--- Update Element (A[0][0] = 100) ---\n";
    Matrix::update(A);

    fin.close();
    return 0;
}

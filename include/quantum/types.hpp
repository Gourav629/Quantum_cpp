#ifndef QUANTUM_TYPES_HPP
#define QUANTUM_TYPES_HPP

#include <complex>
#include <vector>
#include <string>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <iomanip>

namespace quantum {

using Complex = std::complex<double>;
using StateVector = std::vector<Complex>;
using Matrix = std::vector<std::vector<Complex>>;

constexpr double PI = 3.14159265358979323846;
constexpr double EPSILON = 1e-10;

// Create a 2x2 matrix
inline Matrix make_matrix2x2(Complex a00, Complex a01, Complex a10, Complex a11) {
    return {
        {a00, a01},
        {a10, a11}
    };
}

// Tensor product (Kronecker product) of two matrices
inline Matrix tensor_product(const Matrix& A, const Matrix& B) {
    size_t rowsA = A.size();
    size_t colsA = A[0].size();
    size_t rowsB = B.size();
    size_t colsB = B[0].size();

    Matrix result(rowsA * rowsB, std::vector<Complex>(colsA * colsB, 0.0));

    for (size_t i = 0; i < rowsA; ++i) {
        for (size_t j = 0; j < colsA; ++j) {
            for (size_t k = 0; k < rowsB; ++k) {
                for (size_t l = 0; l < colsB; ++l) {
                    result[i * rowsB + k][j * colsB + l] = A[i][j] * B[k][l];
                }
            }
        }
    }
    return result;
}

// Matrix multiplication
inline Matrix matrix_multiply(const Matrix& A, const Matrix& B) {
    size_t rowsA = A.size();
    size_t colsA = A[0].size();
    size_t rowsB = B.size();
    size_t colsB = B[0].size();

    if (colsA != rowsB) {
        throw std::invalid_argument("Matrix dimension mismatch for multiplication");
    }

    Matrix C(rowsA, std::vector<Complex>(colsB, 0.0));
    for (size_t i = 0; i < rowsA; ++i) {
        for (size_t k = 0; k < colsA; ++k) {
            for (size_t j = 0; j < colsB; ++j) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

// Conjugate transpose (Hermitian adjoint) of a matrix
inline Matrix hermitian_adjoint(const Matrix& A) {
    size_t rows = A.size();
    size_t cols = A[0].size();
    Matrix adj(cols, std::vector<Complex>(rows, 0.0));
    for (size_t i = 0; i < rows; ++i) {
        for (size_t j = 0; j < cols; ++j) {
            adj[j][i] = std::conj(A[i][j]);
        }
    }
    return adj;
}

// Check if a matrix is unitary (U^\dagger U = I)
inline bool is_unitary(const Matrix& U) {
    size_t n = U.size();
    if (n == 0 || U[0].size() != n) return false;

    Matrix U_adj = hermitian_adjoint(U);
    Matrix prod = matrix_multiply(U_adj, U);

    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            Complex expected = (i == j) ? Complex(1.0, 0.0) : Complex(0.0, 0.0);
            if (std::abs(prod[i][j] - expected) > 1e-6) {
                return false;
            }
        }
    }
    return true;
}

// Identity matrix of size N x N
inline Matrix identity_matrix(size_t n) {
    Matrix I(n, std::vector<Complex>(n, 0.0));
    for (size_t i = 0; i < n; ++i) {
        I[i][i] = 1.0;
    }
    return I;
}

// Convert bit index to binary string of length num_qubits
inline std::string to_binary_string(size_t index, size_t num_qubits) {
    std::string s(num_qubits, '0');
    for (size_t i = 0; i < num_qubits; ++i) {
        if ((index >> (num_qubits - 1 - i)) & 1) {
            s[i] = '1';
        }
    }
    return s;
}

} // namespace quantum

#endif // QUANTUM_TYPES_HPP

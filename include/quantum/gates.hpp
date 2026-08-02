#ifndef QUANTUM_GATES_HPP
#define QUANTUM_GATES_HPP

#include "types.hpp"

namespace quantum {
namespace gates {

// Single Qubit Matrix Suppliers
inline Matrix H() {
    double inv_sqrt2 = 1.0 / std::sqrt(2.0);
    return make_matrix2x2(inv_sqrt2, inv_sqrt2, inv_sqrt2, -inv_sqrt2);
}

inline Matrix X() {
    return make_matrix2x2(0, 1, 1, 0);
}

inline Matrix Y() {
    return make_matrix2x2(0, Complex(0, -1), Complex(0, 1), 0);
}

inline Matrix Z() {
    return make_matrix2x2(1, 0, 0, -1);
}

inline Matrix S() {
    return make_matrix2x2(1, 0, 0, Complex(0, 1));
}

inline Matrix S_dagger() {
    return make_matrix2x2(1, 0, 0, Complex(0, -1));
}

inline Matrix T() {
    double inv_sqrt2 = 1.0 / std::sqrt(2.0);
    return make_matrix2x2(1, 0, 0, Complex(inv_sqrt2, inv_sqrt2));
}

inline Matrix T_dagger() {
    double inv_sqrt2 = 1.0 / std::sqrt(2.0);
    return make_matrix2x2(1, 0, 0, Complex(inv_sqrt2, -inv_sqrt2));
}

inline Matrix Rx(double theta) {
    double c = std::cos(theta / 2.0);
    double s = std::sin(theta / 2.0);
    return make_matrix2x2(c, Complex(0, -s), Complex(0, -s), c);
}

inline Matrix Ry(double theta) {
    double c = std::cos(theta / 2.0);
    double s = std::sin(theta / 2.0);
    return make_matrix2x2(c, -s, s, c);
}

inline Matrix Rz(double theta) {
    double half_t = theta / 2.0;
    return make_matrix2x2(std::exp(Complex(0, -half_t)), 0, 0, std::exp(Complex(0, half_t)));
}

inline Matrix P(double theta) {
    return make_matrix2x2(1.0, 0.0, 0.0, std::exp(Complex(0, theta)));
}

inline Matrix U(double theta, double phi, double lambda) {
    double c = std::cos(theta / 2.0);
    double s = std::sin(theta / 2.0);
    return make_matrix2x2(
        c,
        -std::exp(Complex(0, lambda)) * s,
        std::exp(Complex(0, phi)) * s,
        std::exp(Complex(0, phi + lambda)) * c
    );
}

// 2-Qubit Gates
inline Matrix CX() {
    return {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 0, 1},
        {0, 0, 1, 0}
    };
}

inline Matrix CZ() {
    return {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, -1}
    };
}

inline Matrix SWAP() {
    return {
        {1, 0, 0, 0},
        {0, 0, 1, 0},
        {0, 1, 0, 0},
        {0, 0, 0, 1}
    };
}

inline Matrix CP(double theta) {
    Complex phase = std::exp(Complex(0, theta));
    return {
        {1, 0, 0, 0},
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, phase}
    };
}

// 3-Qubit Gates
inline Matrix CCX() {
    Matrix m = identity_matrix(8);
    m[6][6] = 0; m[6][7] = 1;
    m[7][6] = 1; m[7][7] = 0;
    return m;
}

inline Matrix CSWAP() {
    Matrix m = identity_matrix(8);
    m[5][5] = 0; m[5][6] = 1;
    m[6][5] = 1; m[6][6] = 0;
    return m;
}

} // namespace gates
} // namespace quantum

#endif // QUANTUM_GATES_HPP

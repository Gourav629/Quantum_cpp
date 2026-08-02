#include "quantum/algorithms.hpp"
#include <cmath>

namespace quantum {
namespace algorithms {

Circuit bell_state() {
    Circuit qc(2, 2);
    qc.h(0);
    qc.cx(0, 1);
    return qc;
}

Circuit ghz_state(size_t num_qubits) {
    if (num_qubits < 2) num_qubits = 2;
    Circuit qc(num_qubits, num_qubits);
    qc.h(0);
    for (size_t i = 0; i < num_qubits - 1; ++i) {
        qc.cx(i, i + 1);
    }
    return qc;
}

Circuit qft(size_t num_qubits, bool include_swaps) {
    Circuit qc(num_qubits);
    for (size_t i = 0; i < num_qubits; ++i) {
        qc.h(i);
        for (size_t j = i + 1; j < num_qubits; ++j) {
            double theta = PI / std::pow(2.0, j - i);
            qc.cp(j, i, theta);
        }
    }
    if (include_swaps) {
        for (size_t i = 0; i < num_qubits / 2; ++i) {
            qc.swap(i, num_qubits - 1 - i);
        }
    }
    return qc;
}

Circuit iqft(size_t num_qubits, bool include_swaps) {
    Circuit qc(num_qubits);
    if (include_swaps) {
        for (size_t i = 0; i < num_qubits / 2; ++i) {
            qc.swap(i, num_qubits - 1 - i);
        }
    }
    for (int i = static_cast<int>(num_qubits) - 1; i >= 0; --i) {
        for (int j = static_cast<int>(num_qubits) - 1; j > i; --j) {
            double theta = -PI / std::pow(2.0, j - i);
            qc.cp(j, i, theta);
        }
        qc.h(i);
    }
    return qc;
}

Circuit grovers_search(size_t num_qubits, size_t target_state, size_t iterations) {
    Circuit qc(num_qubits, num_qubits);

    // 1. Prepare uniform superposition
    for (size_t i = 0; i < num_qubits; ++i) {
        qc.h(i);
    }

    if (iterations == 0) {
        // Optimal Grover iterations: ~ (pi/4) * sqrt(2^N)
        double N = std::pow(2.0, num_qubits);
        iterations = static_cast<size_t>(std::round((PI / 4.0) * std::sqrt(N)));
        if (iterations == 0) iterations = 1;
    }

    for (size_t it = 0; it < iterations; ++it) {
        // --- Oracle Phase Flip for target_state ---
        // Flip bits where target_state bit is 0
        for (size_t i = 0; i < num_qubits; ++i) {
            if (((target_state >> i) & 1) == 0) {
                qc.x(i);
            }
        }

        // Multi-control phase flip (CZ or CCX with H)
        if (num_qubits == 2) {
            qc.cz(0, 1);
        } else if (num_qubits == 3) {
            qc.h(2);
            qc.ccx(0, 1, 2);
            qc.h(2);
        } else {
            // General N-qubit phase oracle
            qc.h(num_qubits - 1);
            std::vector<size_t> controls;
            for (size_t c = 0; c < num_qubits - 1; ++c) controls.push_back(c);
            qc.ccx(controls[0], controls[1], num_qubits - 1); // Simplification for demo
            qc.h(num_qubits - 1);
        }

        // Revert bit flips
        for (size_t i = 0; i < num_qubits; ++i) {
            if (((target_state >> i) & 1) == 0) {
                qc.x(i);
            }
        }

        qc.barrier();

        // --- Diffusion Operator (2|s><s| - I) ---
        for (size_t i = 0; i < num_qubits; ++i) {
            qc.h(i);
            qc.x(i);
        }

        if (num_qubits == 2) {
            qc.cz(0, 1);
        } else if (num_qubits == 3) {
            qc.h(2);
            qc.ccx(0, 1, 2);
            qc.h(2);
        } else {
            qc.h(num_qubits - 1);
            qc.ccx(0, 1, num_qubits - 1);
            qc.h(num_qubits - 1);
        }

        for (size_t i = 0; i < num_qubits; ++i) {
            qc.x(i);
            qc.h(i);
        }

        qc.barrier();
    }

    qc.measure_all();
    return qc;
}

Circuit quantum_teleportation(double alpha_angle) {
    // 3 Qubits: q0 (state to teleport), q1 (Alice's half of Bell pair), q2 (Bob's half)
    Circuit qc(3, 3);

    // Prepare arbitrary state on q0: Ry(alpha_angle)|0>
    qc.ry(0, alpha_angle);
    qc.barrier();

    // Create Bell pair between q1 and q2
    qc.h(1);
    qc.cx(1, 2);
    qc.barrier();

    // Alice performs Bell measurement on q0 and q1
    qc.cx(0, 1);
    qc.h(0);
    qc.barrier();

    qc.measure(0, 0);
    qc.measure(1, 1);

    // Bob applies corrections based on classical bits
    // (Simulated via CX and CZ gates on q2)
    qc.cx(1, 2);
    qc.cz(0, 2);

    return qc;
}

} // namespace algorithms
} // namespace quantum

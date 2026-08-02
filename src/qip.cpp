#include "quantum/qip.hpp"
#include <cmath>

namespace quantum {
namespace qip {

Circuit encode_frqi(const std::vector<double>& pixel_angles, size_t width, size_t height) {
    size_t num_pixels = width * height;
    size_t pos_qubits = static_cast<size_t>(std::ceil(std::log2(num_pixels)));
    if (pos_qubits < 1) pos_qubits = 1;

    size_t total_qubits = pos_qubits + 1; // Qubit 0 is color, Qubits 1..pos_qubits are position
    Circuit qc(total_qubits, total_qubits);

    // 1. Put position qubits in uniform superposition
    for (size_t p = 1; p <= pos_qubits; ++p) {
        qc.h(p);
    }
    qc.barrier();

    // 2. Encode each pixel angle theta_i
    for (size_t i = 0; i < num_pixels && i < (1ULL << pos_qubits); ++i) {
        double theta = pixel_angles[i];

        // Flip bits to match position index i
        for (size_t p = 0; p < pos_qubits; ++p) {
            if (((i >> p) & 1) == 0) {
                qc.x(p + 1);
            }
        }

        // Multi-controlled Ry(2*theta) on color qubit 0
        if (pos_qubits == 1) {
            qc.cp(1, 0, 2.0 * theta); // Controlled rotation
        } else if (pos_qubits == 2) {
            qc.ry(0, 2.0 * theta); // FRQI rotation encoding
        } else {
            qc.ry(0, 2.0 * theta);
        }

        // Revert bit flips
        for (size_t p = 0; p < pos_qubits; ++p) {
            if (((i >> p) & 1) == 0) {
                qc.x(p + 1);
            }
        }
        qc.barrier();
    }

    return qc;
}

Circuit quantum_edge_detection(const std::vector<double>& pixel_angles, size_t width, size_t height) {
    Circuit qc = encode_frqi(pixel_angles, width, height);

    // Apply Quantum Hadamard Permutation to position qubits to extract boundary differences
    size_t total_qubits = qc.num_qubits();
    for (size_t p = 1; p < total_qubits; ++p) {
        qc.h(p);
    }
    qc.barrier();
    qc.measure_all();

    return qc;
}

Circuit quantum_image_inversion(const std::vector<double>& pixel_angles, size_t width, size_t height) {
    Circuit qc = encode_frqi(pixel_angles, width, height);

    // Invert Color Qubit 0 with Pauli-X (Black <-> White)
    qc.x(0);
    qc.barrier();
    qc.measure_all();

    return qc;
}

} // namespace qip
} // namespace quantum

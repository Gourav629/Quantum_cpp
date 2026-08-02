#ifndef QUANTUM_ALGORITHMS_HPP
#define QUANTUM_ALGORITHMS_HPP

#include "circuit.hpp"

namespace quantum {
namespace algorithms {

// Generate Bell State (|Phi+>)
Circuit bell_state();

// Generate GHZ State (N qubits)
Circuit ghz_state(size_t num_qubits);

// Build Quantum Fourier Transform (QFT) circuit
Circuit qft(size_t num_qubits, bool include_swaps = true);

// Build Inverse Quantum Fourier Transform (IQFT) circuit
Circuit iqft(size_t num_qubits, bool include_swaps = true);

// Build Grover's Search Algorithm circuit for a target computational state
Circuit grovers_search(size_t num_qubits, size_t target_state, size_t iterations = 0);

// Build Quantum Teleportation circuit
Circuit quantum_teleportation(double alpha_angle = PI / 3.0);

} // namespace algorithms
} // namespace quantum

#endif // QUANTUM_ALGORITHMS_HPP

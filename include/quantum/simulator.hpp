#ifndef QUANTUM_SIMULATOR_HPP
#define QUANTUM_SIMULATOR_HPP

#include "circuit.hpp"
#include <vector>
#include <string>
#include <map>
#include <random>

namespace quantum {

struct SimulationResult {
    StateVector statevector;
    std::map<std::string, size_t> counts;
    std::vector<double> probabilities;
    std::vector<int> classical_register;
};

class StateVectorSimulator {
public:
    StateVectorSimulator();

    // Run circuit simulation
    SimulationResult run(const Circuit& circuit, size_t shots = 1024);

    // Get current statevector without measurement collapse
    StateVector execute_statevector(const Circuit& circuit);

    // Compute expectation value <psi|O|psi> for single/multi-qubit operator
    double expectation_value(const StateVector& state, const Matrix& observable, const std::vector<size_t>& target_qubits);

private:
    void apply_gate(StateVector& state, size_t num_qubits, const GateOp& op);
    void apply_single_qubit_gate(StateVector& state, size_t num_qubits, size_t target, const Matrix& mat);
    void apply_controlled_single_qubit_gate(StateVector& state, size_t num_qubits, size_t control, size_t target, const Matrix& mat);
    void apply_multi_controlled_single_qubit_gate(StateVector& state, size_t num_qubits, const std::vector<size_t>& controls, size_t target, const Matrix& mat);
    void apply_swap_gate(StateVector& state, size_t num_qubits, size_t q1, size_t q2);

    int measure_qubit(StateVector& state, size_t num_qubits, size_t target, std::mt19937_64& rng);
};

} // namespace quantum

#endif // QUANTUM_SIMULATOR_HPP

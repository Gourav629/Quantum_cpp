#include "quantum/simulator.hpp"
#include <cmath>
#include <stdexcept>
#include <chrono>
#include <iostream>

namespace quantum {

StateVectorSimulator::StateVectorSimulator() {}

StateVector StateVectorSimulator::execute_statevector(const Circuit& circuit) {
    size_t num_qubits = circuit.num_qubits();
    size_t dim = 1ULL << num_qubits;
    StateVector state(dim, 0.0);
    state[0] = 1.0; // Initial state |0...0>

    for (const auto& op : circuit.operations()) {
        if (op.type != GateType::MEASURE && op.type != GateType::BARRIER) {
            apply_gate(state, num_qubits, op);
        }
    }
    return state;
}

SimulationResult StateVectorSimulator::run(const Circuit& circuit, size_t shots) {
    size_t num_qubits = circuit.num_qubits();
    size_t num_clbits = circuit.num_clbits();

    SimulationResult result;
    result.classical_register.resize(num_clbits, 0);

    // Initial state simulation
    StateVector initial_state = execute_statevector(circuit);
    result.statevector = initial_state;

    // Calculate probabilities
    size_t dim = initial_state.size();
    result.probabilities.resize(dim);
    for (size_t i = 0; i < dim; ++i) {
        result.probabilities[i] = std::norm(initial_state[i]);
    }

    // Shot sampling
    std::mt19937_64 rng(std::chrono::system_clock::now().time_since_epoch().count());
    std::discrete_distribution<size_t> dist(result.probabilities.begin(), result.probabilities.end());

    for (size_t s = 0; s < shots; ++s) {
        size_t sample_idx = dist(rng);
        std::string bitstring = to_binary_string(sample_idx, num_qubits);
        result.counts[bitstring]++;
    }

    return result;
}

void StateVectorSimulator::apply_gate(StateVector& state, size_t num_qubits, const GateOp& op) {
    switch (op.type) {
        case GateType::H:
        case GateType::X:
        case GateType::Y:
        case GateType::Z:
        case GateType::S:
        case GateType::Sdg:
        case GateType::T:
        case GateType::Tdg:
        case GateType::Rx:
        case GateType::Ry:
        case GateType::Rz:
        case GateType::P:
        case GateType::U:
            apply_single_qubit_gate(state, num_qubits, op.targets[0], op.matrix);
            break;

        case GateType::CX:
            apply_controlled_single_qubit_gate(state, num_qubits, op.controls[0], op.targets[0], gates::X());
            break;

        case GateType::CZ:
            apply_controlled_single_qubit_gate(state, num_qubits, op.controls[0], op.targets[0], gates::Z());
            break;

        case GateType::CP:
            apply_controlled_single_qubit_gate(state, num_qubits, op.controls[0], op.targets[0], gates::P(op.params[0]));
            break;

        case GateType::SWAP:
            apply_swap_gate(state, num_qubits, op.targets[0], op.targets[1]);
            break;

        case GateType::CCX:
            apply_multi_controlled_single_qubit_gate(state, num_qubits, op.controls, op.targets[0], gates::X());
            break;

        case GateType::CSWAP:
            // Controlled SWAP
            {
                size_t c = op.controls[0];
                size_t q1 = op.targets[0];
                size_t q2 = op.targets[1];
                size_t dim = 1ULL << num_qubits;
                for (size_t i = 0; i < dim; ++i) {
                    if ((i & (1ULL << c)) != 0) { // Control is set
                        size_t b1 = (i >> q1) & 1ULL;
                        size_t b2 = (i >> q2) & 1ULL;
                        if (b1 != b2) {
                            size_t j = i ^ ((1ULL << q1) | (1ULL << q2));
                            if (i < j) {
                                std::swap(state[i], state[j]);
                            }
                        }
                    }
                }
            }
            break;

        case GateType::CUSTOM:
            if (op.targets.size() == 1 && op.controls.empty()) {
                apply_single_qubit_gate(state, num_qubits, op.targets[0], op.matrix);
            } else if (op.targets.size() == 1 && op.controls.size() == 1) {
                apply_controlled_single_qubit_gate(state, num_qubits, op.controls[0], op.targets[0], op.matrix);
            }
            break;

        default:
            break;
    }
}

void StateVectorSimulator::apply_single_qubit_gate(StateVector& state, size_t num_qubits, size_t target, const Matrix& mat) {
    size_t dim = 1ULL << num_qubits;
    size_t mask = 1ULL << target;

    Complex u00 = mat[0][0];
    Complex u01 = mat[0][1];
    Complex u10 = mat[1][0];
    Complex u11 = mat[1][1];

    for (size_t i = 0; i < dim; ++i) {
        if ((i & mask) == 0) {
            size_t i0 = i;
            size_t i1 = i | mask;

            Complex v0 = state[i0];
            Complex v1 = state[i1];

            state[i0] = u00 * v0 + u01 * v1;
            state[i1] = u10 * v0 + u11 * v1;
        }
    }
}

void StateVectorSimulator::apply_controlled_single_qubit_gate(StateVector& state, size_t num_qubits, size_t control, size_t target, const Matrix& mat) {
    size_t dim = 1ULL << num_qubits;
    size_t ctrl_mask = 1ULL << control;
    size_t tgt_mask = 1ULL << target;

    Complex u00 = mat[0][0];
    Complex u01 = mat[0][1];
    Complex u10 = mat[1][0];
    Complex u11 = mat[1][1];

    for (size_t i = 0; i < dim; ++i) {
        // Apply only if control bit is 1 and target bit is 0
        if ((i & ctrl_mask) != 0 && (i & tgt_mask) == 0) {
            size_t i0 = i;
            size_t i1 = i | tgt_mask;

            Complex v0 = state[i0];
            Complex v1 = state[i1];

            state[i0] = u00 * v0 + u01 * v1;
            state[i1] = u10 * v0 + u11 * v1;
        }
    }
}

void StateVectorSimulator::apply_multi_controlled_single_qubit_gate(StateVector& state, size_t num_qubits, const std::vector<size_t>& controls, size_t target, const Matrix& mat) {
    size_t dim = 1ULL << num_qubits;
    size_t ctrl_combined_mask = 0;
    for (size_t c : controls) {
        ctrl_combined_mask |= (1ULL << c);
    }
    size_t tgt_mask = 1ULL << target;

    Complex u00 = mat[0][0];
    Complex u01 = mat[0][1];
    Complex u10 = mat[1][0];
    Complex u11 = mat[1][1];

    for (size_t i = 0; i < dim; ++i) {
        if ((i & ctrl_combined_mask) == ctrl_combined_mask && (i & tgt_mask) == 0) {
            size_t i0 = i;
            size_t i1 = i | tgt_mask;

            Complex v0 = state[i0];
            Complex v1 = state[i1];

            state[i0] = u00 * v0 + u01 * v1;
            state[i1] = u10 * v0 + u11 * v1;
        }
    }
}

void StateVectorSimulator::apply_swap_gate(StateVector& state, size_t num_qubits, size_t q1, size_t q2) {
    size_t dim = 1ULL << num_qubits;
    size_t mask1 = 1ULL << q1;
    size_t mask2 = 1ULL << q2;

    for (size_t i = 0; i < dim; ++i) {
        size_t b1 = (i & mask1) ? 1 : 0;
        size_t b2 = (i & mask2) ? 1 : 0;
        if (b1 != b2 && b1 == 0) { // Swap pair once
            size_t j = i ^ (mask1 | mask2);
            std::swap(state[i], state[j]);
        }
    }
}

double StateVectorSimulator::expectation_value(const StateVector& state, const Matrix& observable, const std::vector<size_t>& target_qubits) {
    // Computes <psi| O |psi>
    size_t dim = state.size();
    StateVector O_psi(dim, 0.0);

    // Apply observable operator to copy of state
    O_psi = state;
    size_t num_qubits = static_cast<size_t>(std::log2(dim));

    if (target_qubits.size() == 1) {
        apply_single_qubit_gate(O_psi, num_qubits, target_qubits[0], observable);
    }

    Complex exp_val = 0.0;
    for (size_t i = 0; i < dim; ++i) {
        exp_val += std::conj(state[i]) * O_psi[i];
    }
    return exp_val.real();
}

} // namespace quantum

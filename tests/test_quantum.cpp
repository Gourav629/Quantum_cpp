#include "quantum/types.hpp"
#include "quantum/gates.hpp"
#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/algorithms.hpp"
#include <iostream>
#include <cassert>
#include <cmath>

void test_gate_unitarity() {
    std::cout << "[Test] Verifying Gate Unitarity... ";
    assert(quantum::is_unitary(quantum::gates::H()));
    assert(quantum::is_unitary(quantum::gates::X()));
    assert(quantum::is_unitary(quantum::gates::Y()));
    assert(quantum::is_unitary(quantum::gates::Z()));
    assert(quantum::is_unitary(quantum::gates::S()));
    assert(quantum::is_unitary(quantum::gates::T()));
    assert(quantum::is_unitary(quantum::gates::Rx(1.23)));
    assert(quantum::is_unitary(quantum::gates::Ry(0.45)));
    assert(quantum::is_unitary(quantum::gates::Rz(2.11)));
    assert(quantum::is_unitary(quantum::gates::CX()));
    assert(quantum::is_unitary(quantum::gates::CZ()));
    assert(quantum::is_unitary(quantum::gates::SWAP()));
    assert(quantum::is_unitary(quantum::gates::CCX()));
    std::cout << "PASSED!\n";
}

void test_bell_state_entanglement() {
    std::cout << "[Test] Verifying Bell State Entanglement... ";
    quantum::Circuit bell = quantum::algorithms::bell_state();
    quantum::StateVectorSimulator sim;
    quantum::StateVector sv = sim.execute_statevector(bell);

    // Should be 1/sqrt(2) |00> + 1/sqrt(2) |11>
    double expected_amp = 1.0 / std::sqrt(2.0);
    assert(std::abs(sv[0] - expected_amp) < 1e-6); // |00>
    assert(std::abs(sv[1]) < 1e-6);                // |01>
    assert(std::abs(sv[2]) < 1e-6);                // |10>
    assert(std::abs(sv[3] - expected_amp) < 1e-6); // |11>
    std::cout << "PASSED!\n";
}

void test_grover_search() {
    std::cout << "[Test] Verifying Grover Search... ";
    size_t target = 5; // |101>
    quantum::Circuit grover = quantum::algorithms::grovers_search(3, target);
    quantum::StateVectorSimulator sim;
    quantum::SimulationResult res = sim.run(grover, 1000);

    // Target state |101> should have the highest count (> 80%)
    size_t target_count = res.counts["101"];
    assert(target_count > 750);
    std::cout << "PASSED! (Target count: " << target_count << "/1000)\n";
}

int main() {
    std::cout << "========================================\n";
    std::cout << "   RUNNING QUANTUM C++ UNIT TEST SUITE  \n";
    std::cout << "========================================\n";

    test_gate_unitarity();
    test_bell_state_entanglement();
    test_grover_search();

    std::cout << "\nALL UNIT TESTS PASSED SUCCESSFULLY! ✅\n";
    return 0;
}

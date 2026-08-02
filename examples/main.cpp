#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/drawer.hpp"
#include "quantum/qasm.hpp"
#include "quantum/algorithms.hpp"
#include <iostream>
#include <iomanip>

void demo_bell_state() {
    std::cout << "========================================\n";
    std::cout << "       1. BELL STATE DEMONSTRATION      \n";
    std::cout << "========================================\n";

    quantum::Circuit bell = quantum::algorithms::bell_state();
    bell.measure_all();

    std::cout << "\n[Circuit ASCII Diagram]:\n";
    std::cout << quantum::CircuitDrawer::draw(bell);

    quantum::StateVectorSimulator sim;
    quantum::SimulationResult res = sim.run(bell, 1000);

    std::cout << "\n[Simulation Results (1000 Shots)]:\n";
    for (const auto& [bitstring, count] : res.counts) {
        std::cout << "  State |" << bitstring << "> : " << count << " shots ("
                  << (count / 10.0) << "%)\n";
    }

    std::cout << "\n[OpenQASM 2.0 Export]:\n";
    std::cout << quantum::QASMExporter::to_qasm(bell);
}

void demo_grover_search() {
    std::cout << "\n========================================\n";
    std::cout << "     2. GROVER'S SEARCH (Target |101>)  \n";
    std::cout << "========================================\n";

    size_t target_state = 5; // |101>
    quantum::Circuit grover = quantum::algorithms::grovers_search(3, target_state);

    std::cout << "\n[Circuit ASCII Diagram]:\n";
    std::cout << quantum::CircuitDrawer::draw(grover);

    quantum::StateVectorSimulator sim;
    quantum::SimulationResult res = sim.run(grover, 2048);

    std::cout << "\n[Simulation Results (2048 Shots)]:\n";
    for (const auto& [bitstring, count] : res.counts) {
        std::cout << "  State |" << bitstring << "> : " << count << " shots ("
                  << std::fixed << std::setprecision(1) << (count / 20.48) << "%)\n";
    }
}

void demo_qft() {
    std::cout << "\n========================================\n";
    std::cout << " 3. QUANTUM FOURIER TRANSFORM (3 Qubits)\n";
    std::cout << "========================================\n";

    quantum::Circuit qft_circ = quantum::algorithms::qft(3);

    std::cout << "\n[Circuit ASCII Diagram]:\n";
    std::cout << quantum::CircuitDrawer::draw(qft_circ);

    quantum::StateVectorSimulator sim;
    quantum::StateVector sv = sim.execute_statevector(qft_circ);

    std::cout << "\n[Final Statevector Amplitudes]:\n";
    for (size_t i = 0; i < sv.size(); ++i) {
        std::string basis = quantum::to_binary_string(i, 3);
        std::cout << "  |" << basis << "> : " << sv[i]
                  << "  (Prob: " << std::norm(sv[i]) << ")\n";
    }
}

int main() {
    std::cout << "┌──────────────────────────────────────────────┐\n";
    std::cout << "│      QUANTUM COMPUTING C++ PACKAGE DEMO      │\n";
    std::cout << "└──────────────────────────────────────────────┘\n";

    demo_bell_state();
    demo_grover_search();
    demo_qft();

    return 0;
}

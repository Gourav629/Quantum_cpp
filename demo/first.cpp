#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/drawer.hpp"
#include "quantum/qasm.hpp"
#include "quantum/algorithms.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>

void print_header(const std::string& title) {
    std::cout << "\n========================================================\n";
    std::cout << "  " << title << "\n";
    std::cout << "========================================================\n";
}

// --------------------------------------------------------------------
// FEATURE 1: Custom Gate & Full Gate Set Construction
// --------------------------------------------------------------------
void demo_feature_gates() {
    print_header("FEATURE 1: Complete Quantum Gate Set & Custom Unitaries");

    quantum::Circuit qc(3, 3);

    // Single Qubit Gates
    qc.h(0);               // Hadamard
    qc.x(1);               // Pauli-X (NOT)
    qc.y(2);               // Pauli-Y
    qc.z(0);               // Pauli-Z
    qc.s(1);               // Phase S
    qc.t(2);               // Phase T

    // Parametric & Rotation Gates
    qc.rx(0, quantum::PI / 4.0); // Rx(pi/4)
    qc.ry(1, quantum::PI / 2.0); // Ry(pi/2)
    qc.rz(2, quantum::PI / 3.0); // Rz(pi/3)
    qc.u(0, quantum::PI / 4.0, 0.0, quantum::PI / 2.0); // Universal U3

    // Controlled & Multi-Qubit Gates
    qc.cx(0, 1);           // CNOT (control: 0, target: 1)
    qc.cz(1, 2);           // CZ (control: 1, target: 2)
    qc.swap(0, 2);         // SWAP qubits 0 and 2
    qc.ccx(0, 1, 2);       // Toffoli (CCX)

    // Custom 1-qubit Unitary Matrix Gate (Root-NOT / sqrt(X))
    quantum::Complex inv2(0.5, 0.5);
    quantum::Complex inv2_neg(0.5, -0.5);
    quantum::Matrix sqrtX = {
        {inv2, inv2_neg},
        {inv2_neg, inv2}
    };
    qc.custom("sqrtX", {0}, sqrtX);

    // Barriers and Measurements
    qc.barrier();
    qc.measure_all();

    std::cout << "Circuit Qubits: " << qc.num_qubits() << "\n";
    std::cout << "Circuit Depth:  " << qc.depth() << "\n";
    std::cout << "Total Gates:    " << qc.gate_count() << "\n";

    std::cout << "\n[Terminal Circuit Diagram]:\n";
    std::cout << quantum::CircuitDrawer::draw(qc);
}

// --------------------------------------------------------------------
// FEATURE 2: StateVector Simulator & Expectation Values
// --------------------------------------------------------------------
void demo_feature_simulator() {
    print_header("FEATURE 2: StateVector Simulation & Expectation Values");

    // Superposition State |+> on q0
    quantum::Circuit qc(2);
    qc.h(0);
    qc.cx(0, 1); // Bell state (|00> + |11>) / sqrt(2)

    quantum::StateVectorSimulator sim;
    
    // 1. Get exact statevector amplitudes
    quantum::StateVector sv = sim.execute_statevector(qc);
    std::cout << "[Exact StateVector Amplitudes]:\n";
    for (size_t i = 0; i < sv.size(); ++i) {
        std::string basis = quantum::to_binary_string(i, 2);
        std::cout << "  |" << basis << "> : " << std::fixed << std::setprecision(4)
                  << sv[i] << " (Probability: " << std::norm(sv[i]) << ")\n";
    }

    // 2. Shot-based Monte Carlo Measurement Sampling
    quantum::SimulationResult res = sim.run(qc, 2048);
    std::cout << "\n[Measurement Shot Results (2048 Shots)]:\n";
    for (const auto& [bitstring, count] : res.counts) {
        std::cout << "  State |" << bitstring << "> : " << count << " shots ("
                  << std::setprecision(1) << (count / 20.48) << "%)\n";
    }

    // 3. Compute Expectation Value <psi| Z |psi> on qubit 0
    double exp_z = sim.expectation_value(sv, quantum::gates::Z(), {0});
    std::cout << "\nExpectation Value <Z_0> = " << exp_z << " (0.0 expected for Bell state)\n";
}

// --------------------------------------------------------------------
// FEATURE 3: OpenQASM 2.0 & JSON Serialization
// --------------------------------------------------------------------
void demo_feature_qasm() {
    print_header("FEATURE 3: OpenQASM 2.0 & JSON Circuit Export");

    quantum::Circuit bell = quantum::algorithms::bell_state();
    bell.measure_all();

    // Export to OpenQASM 2.0
    std::string qasm_str = quantum::QASMExporter::to_qasm(bell);
    std::cout << "[Exported OpenQASM 2.0 Code]:\n" << qasm_str;

    // Export to JSON
    std::string json_str = quantum::QASMExporter::to_json(bell);
    std::cout << "\n[Exported JSON Code for Web Visualizer]:\n" << json_str;

    // Automatically save to vis/circuit.json for web app visualization
    std::ofstream json_file("vis/circuit.json");
    if (json_file.is_open()) {
        json_file << json_str;
        json_file.close();
        std::cout << "\n[Saved to vis/circuit.json for Web Visualizer!]\n";
    }

    // Parse QASM back into C++ Circuit
    quantum::Circuit imported = quantum::QASMExporter::from_qasm(qasm_str);
    std::cout << "\nReimported Circuit Qubits: " << imported.num_qubits() 
              << ", Gate Count: " << imported.gate_count() << "\n";
}

// --------------------------------------------------------------------
// FEATURE 4: Pre-built Quantum Algorithms
// --------------------------------------------------------------------
void demo_feature_algorithms() {
    print_header("FEATURE 4: Quantum Algorithms Suite");

    quantum::StateVectorSimulator sim;

    // A. Grover's Search Algorithm for target state |101> (5)
    std::cout << "--> A. Grover's Search Algorithm (Searching for target |101>):\n";
    size_t target_state = 5; // |101>
    quantum::Circuit grover = quantum::algorithms::grovers_search(3, target_state);

    std::cout << quantum::CircuitDrawer::draw(grover);
    quantum::SimulationResult grover_res = sim.run(grover, 1000);
    
    std::cout << "Grover Search Results (1000 shots):\n";
    for (const auto& [state, count] : grover_res.counts) {
        std::cout << "  |" << state << "> : " << count << " shots"
                  << (state == "101" ? " <-- TARGET AMPLIFIED!" : "") << "\n";
    }

    // B. Quantum Fourier Transform (QFT)
    std::cout << "\n--> B. 3-Qubit Quantum Fourier Transform (QFT):\n";
    quantum::Circuit qft_circ = quantum::algorithms::qft(3);
    std::cout << quantum::CircuitDrawer::draw(qft_circ);

    // C. Quantum Teleportation
    std::cout << "\n--> C. Quantum Teleportation Circuit:\n";
    quantum::Circuit teleport = quantum::algorithms::quantum_teleportation(quantum::PI / 3.0);
    std::cout << quantum::CircuitDrawer::draw(teleport);
}

// --------------------------------------------------------------------
// MAIN ENTRY POINT
// --------------------------------------------------------------------
int main() {
    std::cout << "┌────────────────────────────────────────────────────────┐\n";
    std::cout << "│      QUANTUM C++ PACKAGE COMPLETE FEATURE DEMO         │\n";
    std::cout << "└────────────────────────────────────────────────────────┘\n";

    demo_feature_gates();
    demo_feature_simulator();
    demo_feature_qasm();
    demo_feature_algorithms();

    std::cout << "\n========================================================\n";
    std::cout << "  ALL FEATURES DEMONSTRATED SUCCESSFULLY! ⚛️\n";
    std::cout << "========================================================\n";

    return 0;
}

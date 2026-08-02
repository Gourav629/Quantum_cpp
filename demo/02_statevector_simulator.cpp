#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/drawer.hpp"
#include "quantum/qasm.hpp"
#include <iostream>
#include <fstream>
#include <iomanip>

int main() {
    std::cout << "========================================================\n";
    std::cout << "  DEMO 2: StateVector Simulator & Expectation Values\n";
    std::cout << "========================================================\n\n";

    // Create 2-qubit Bell State circuit (|00> + |11>) / sqrt(2)
    quantum::Circuit qc(2, 2);
    qc.h(0);
    qc.cx(0, 1);
    qc.measure_all();

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 1: Terminal Console ASCII Diagram
    // -----------------------------------------------------------------
    std::cout << "--- [VISUALIZATION 1: Terminal Console Diagram] ---\n";
    std::cout << quantum::CircuitDrawer::draw(qc);

    // Run Simulation
    quantum::StateVectorSimulator sim;
    
    // 1. Compute exact state vector amplitudes
    quantum::StateVector sv = sim.execute_statevector(qc);
    std::cout << "[Exact StateVector Amplitudes]:\n";
    for (size_t i = 0; i < sv.size(); ++i) {
        std::string basis = quantum::to_binary_string(i, 2);
        std::cout << "  |" << basis << "> : " << std::fixed << std::setprecision(4)
                  << sv[i] << " (Probability: " << std::norm(sv[i]) << ")\n";
    }

    // 2. Shot Sampling (2048 Shots)
    quantum::SimulationResult res = sim.run(qc, 2048);
    std::cout << "\n[2048 Measurement Shots Distribution]:\n";
    for (const auto& [bitstring, count] : res.counts) {
        std::cout << "  State |" << bitstring << "> : " << count << " shots ("
                  << std::setprecision(1) << (count / 20.48) << "%)\n";
    }

    // 3. Compute Expectation Value <Z_0>
    double exp_z = sim.expectation_value(sv, quantum::gates::Z(), {0});
    std::cout << "\nExpectation Value <Z_0> = " << exp_z << " (Expected: 0.0 for entangled pair)\n";

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 2: Web Visualizer JSON Export
    // -----------------------------------------------------------------
    std::cout << "\n--- [VISUALIZATION 2: Web Visualizer Export] ---\n";
    std::string json_str = quantum::QASMExporter::to_json(qc);

    std::ofstream file("vis/02_simulator.json");
    if (!file.is_open()) file.open("../vis/02_simulator.json");
    if (file.is_open()) {
        file << json_str;
        file.close();
        std::cout << "✅ Exported JSON saved to: vis/02_simulator.json\n";
    }

    std::cout << "🌐 Open vis/index.html in browser and import vis/02_simulator.json for 3D Bloch sphere & state inspector!\n";

    return 0;
}

#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/drawer.hpp"
#include "quantum/qasm.hpp"
#include "quantum/algorithms.hpp"
#include <iostream>
#include <fstream>

int main() {
    std::cout << "========================================================\n";
    std::cout << "  DEMO 4: 3-Qubit Quantum Fourier Transform (QFT)\n";
    std::cout << "========================================================\n\n";

    // Build 3-qubit QFT circuit
    quantum::Circuit qc = quantum::algorithms::qft(3);

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 1: Terminal Console ASCII Diagram
    // -----------------------------------------------------------------
    std::cout << "--- [VISUALIZATION 1: Terminal Console Diagram] ---\n";
    std::cout << quantum::CircuitDrawer::draw(qc);

    // Run Simulation
    quantum::StateVectorSimulator sim;
    quantum::StateVector sv = sim.execute_statevector(qc);

    std::cout << "[Final QFT StateVector Amplitudes]:\n";
    for (size_t i = 0; i < sv.size(); ++i) {
        std::string basis = quantum::to_binary_string(i, 3);
        std::cout << "  |" << basis << "> : " << sv[i] << " (Prob: " << std::norm(sv[i]) << ")\n";
    }

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 2: Web Visualizer JSON Export
    // -----------------------------------------------------------------
    std::cout << "\n--- [VISUALIZATION 2: Web Visualizer Export] ---\n";
    std::string json_str = quantum::QASMExporter::to_json(qc);

    std::ofstream file("vis/04_qft.json");
    if (!file.is_open()) file.open("../vis/04_qft.json");
    if (file.is_open()) {
        file << json_str;
        file.close();
        std::cout << "✅ Exported JSON saved to: vis/04_qft.json\n";
    }

    std::cout << "🌐 Open vis/index.html in browser and import vis/04_qft.json to view SVG wires and phase gauges!\n";

    return 0;
}

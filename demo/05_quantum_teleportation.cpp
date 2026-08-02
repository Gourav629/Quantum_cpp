#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/drawer.hpp"
#include "quantum/qasm.hpp"
#include "quantum/algorithms.hpp"
#include <iostream>
#include <fstream>

int main() {
    std::cout << "========================================================\n";
    std::cout << "  DEMO 5: Quantum Teleportation Protocol\n";
    std::cout << "========================================================\n\n";

    // Build Quantum Teleportation circuit with initial state angle Ry(pi/3)
    quantum::Circuit qc = quantum::algorithms::quantum_teleportation(quantum::PI / 3.0);

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 1: Terminal Console ASCII Diagram
    // -----------------------------------------------------------------
    std::cout << "--- [VISUALIZATION 1: Terminal Console Diagram] ---\n";
    std::cout << quantum::CircuitDrawer::draw(qc);

    // Run Simulation
    quantum::StateVectorSimulator sim;
    quantum::SimulationResult res = sim.run(qc, 1000);

    std::cout << "[Teleportation Measurement Results (1000 Shots)]:\n";
    for (const auto& [state, count] : res.counts) {
        std::cout << "  State |" << state << "> : " << count << " shots\n";
    }

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 2: Web Visualizer JSON Export
    // -----------------------------------------------------------------
    std::cout << "\n--- [VISUALIZATION 2: Web Visualizer Export] ---\n";
    std::string json_str = quantum::QASMExporter::to_json(qc);

    std::ofstream file("vis/05_teleport.json");
    if (!file.is_open()) file.open("../vis/05_teleport.json");
    if (file.is_open()) {
        file << json_str;
        file.close();
        std::cout << "✅ Exported JSON saved to: vis/05_teleport.json\n";
    }

    std::cout << "🌐 Open vis/index.html in browser and import vis/05_teleport.json to trace quantum state teleportation!\n";

    return 0;
}

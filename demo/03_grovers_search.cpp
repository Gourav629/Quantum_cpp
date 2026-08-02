#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/drawer.hpp"
#include "quantum/qasm.hpp"
#include "quantum/algorithms.hpp"
#include <iostream>
#include <fstream>

int main() {
    std::cout << "========================================================\n";
    std::cout << "  DEMO 3: Grover's Quantum Search Algorithm (|101>)\n";
    std::cout << "========================================================\n\n";

    // Target state: |101> (decimal 5) on 3 qubits
    size_t target_state = 5;
    quantum::Circuit qc = quantum::algorithms::grovers_search(3, target_state);

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 1: Terminal Console ASCII Diagram
    // -----------------------------------------------------------------
    std::cout << "--- [VISUALIZATION 1: Terminal Console Diagram] ---\n";
    std::cout << quantum::CircuitDrawer::draw(qc);

    // Run Simulation
    quantum::StateVectorSimulator sim;
    quantum::SimulationResult res = sim.run(qc, 1000);

    std::cout << "[Grover Search Results (1000 Shots)]:\n";
    for (const auto& [state, count] : res.counts) {
        std::cout << "  State |" << state << "> : " << count << " shots"
                  << (state == "101" ? " <-- TARGET AMPLIFIED! ✅" : "") << "\n";
    }

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 2: Web Visualizer JSON Export
    // -----------------------------------------------------------------
    std::cout << "\n--- [VISUALIZATION 2: Web Visualizer Export] ---\n";
    std::string json_str = quantum::QASMExporter::to_json(qc);

    std::ofstream file("vis/03_grover.json");
    if (!file.is_open()) file.open("../vis/03_grover.json");
    if (file.is_open()) {
        file << json_str;
        file.close();
        std::cout << "✅ Exported JSON saved to: vis/03_grover.json\n";
    }

    std::cout << "🌐 Open vis/index.html in browser and import vis/03_grover.json to step through Grover's diffusion operator!\n";

    return 0;
}

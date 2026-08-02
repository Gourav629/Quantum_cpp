#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/drawer.hpp"
#include "quantum/qasm.hpp"
#include "quantum/qip.hpp"
#include <iostream>
#include <fstream>
#include <vector>

int main() {
    std::cout << "========================================================\n";
    std::cout << "  DEMO 6: Quantum Image Processing (FRQI & Edge Detection)\n";
    std::cout << "========================================================\n\n";

    // Define 2x2 Image Grayscale Pixel Angles (theta in radians [0, pi/2])
    // Pixel 0 (Top-Left):     Black   (theta = 0.0)
    // Pixel 1 (Top-Right):    Grey    (theta = pi/4)
    // Pixel 2 (Bottom-Left):  White   (theta = pi/2)
    // Pixel 3 (Bottom-Right): Dark    (theta = pi/6)
    std::vector<double> pixel_angles = {
        0.0,
        quantum::PI / 4.0,
        quantum::PI / 2.0,
        quantum::PI / 6.0
    };

    // 1. Encode FRQI Quantum Image
    quantum::Circuit frqi_circuit = quantum::qip::encode_frqi(pixel_angles, 2, 2);

    // 2. Quantum Image Inversion (Black <-> White)
    quantum::Circuit inverted_circuit = quantum::qip::quantum_image_inversion(pixel_angles, 2, 2);

    // 3. Quantum Image Edge Detection
    quantum::Circuit edge_circuit = quantum::qip::quantum_edge_detection(pixel_angles, 2, 2);

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 1: Terminal Console ASCII Diagram
    // -----------------------------------------------------------------
    std::cout << "--- [VISUALIZATION 1: FRQI Quantum Image Circuit Diagram] ---\n";
    std::cout << quantum::CircuitDrawer::draw(frqi_circuit);

    // Run Simulation
    quantum::StateVectorSimulator sim;
    quantum::SimulationResult res = sim.run(inverted_circuit, 1024);

    std::cout << "[Quantum Image Measurement Shots (1024 Shots)]:\n";
    for (const auto& [bitstring, count] : res.counts) {
        std::cout << "  State |" << bitstring << "> : " << count << " shots\n";
    }

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 2: Web Visualizer JSON Export
    // -----------------------------------------------------------------
    std::cout << "\n--- [VISUALIZATION 2: Web Visualizer Export] ---\n";
    std::string json_str = quantum::QASMExporter::to_json(frqi_circuit);

    std::ofstream file("vis/06_qip.json");
    if (!file.is_open()) file.open("../vis/06_qip.json");
    if (file.is_open()) {
        file << json_str;
        file.close();
        std::cout << "✅ Exported JSON saved to: vis/06_qip.json\n";
    }

    std::cout << "🌐 Open vis/index.html in browser and switch to the 'Quantum Image Processing' tab to view decoded 2D Image Pixels!\n";

    return 0;
}

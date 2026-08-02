#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/drawer.hpp"
#include "quantum/qasm.hpp"
#include <iostream>
#include <fstream>

int main() {
    std::cout << "========================================================\n";
    std::cout << "  DEMO 1: Quantum Gates Set & Custom Unitary Matrices\n";
    std::cout << "========================================================\n\n";

    // 1. Create a 3-qubit quantum circuit
    quantum::Circuit qc(3, 3);

    // Single Qubit Gates
    qc.h(0);
    qc.x(1);
    qc.y(2);
    qc.z(0);
    qc.s(1);
    qc.t(2);

    // Rotations & Universal Gates
    qc.rx(0, quantum::PI / 4.0);
    qc.ry(1, quantum::PI / 2.0);
    qc.rz(2, quantum::PI / 3.0);

    // Controlled & Multi-Qubit Gates
    qc.cx(0, 1);
    qc.cz(1, 2);
    qc.swap(0, 2);
    qc.ccx(0, 1, 2);

    // Custom 1-qubit Unitary Matrix (sqrt(X) gate)
    quantum::Complex inv2(0.5, 0.5);
    quantum::Complex inv2_neg(0.5, -0.5);
    quantum::Matrix sqrtX = {
        {inv2, inv2_neg},
        {inv2_neg, inv2}
    };
    qc.custom("sqrtX", {0}, sqrtX);

    qc.barrier();
    qc.measure_all();

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 1: Terminal Console ASCII Diagram
    // -----------------------------------------------------------------
    std::cout << "--- [VISUALIZATION 1: Terminal Console Diagram] ---\n";
    std::cout << quantum::CircuitDrawer::draw(qc);

    // -----------------------------------------------------------------
    // VISUALIZATION OPTION 2: Web Visualizer JSON / QASM Export
    // -----------------------------------------------------------------
    std::cout << "\n--- [VISUALIZATION 2: Web Visualizer Export] ---\n";
    std::string json_str = quantum::QASMExporter::to_json(qc);

    std::ofstream file("vis/01_gates.json");
    if (!file.is_open()) file.open("../vis/01_gates.json");
    if (file.is_open()) {
        file << json_str;
        file.close();
        std::cout << "✅ Exported JSON saved to: vis/01_gates.json\n";
    }

    std::cout << "🌐 Open vis/index.html in browser and import vis/01_gates.json to view SVG Diagram, Bloch Sphere, and Statevector!\n";

    return 0;
}

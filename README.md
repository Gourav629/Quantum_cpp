# ⚛️ Quantum Computing & Quantum Image Processing (QIP) C++ Framework

[![C++ Standard](https://img.shields.io/badge/C%2B%2B-17-blue.svg)](https://en.wikipedia.org/wiki/C%2B%2B17)
[![Build System](https://img.shields.io/badge/Build-CMake%20%7C%20MinGW-brightgreen.svg)](https://cmake.org/)
[![OpenQASM](https://img.shields.io/badge/Specification-OpenQASM%202.0-purple.svg)](https://github.com/openqasm/openqasm)
[![License](https://img.shields.io/badge/License-MIT-orange.svg)](LICENSE)

A modern, high-performance C++17 quantum computing library (`quantum_core`) and interactive Web-based Quantum Circuit & Image Processing Studio (`quantum_vis`) built completely from scratch.

---

## 🚀 Key Features

### 1. `quantum_core` (C++ Library)
- **High-Performance Statevector Simulator**: Optimized $O(2^N)$ bit-manipulation simulator for up to 20+ qubits without heavy matrix allocations.
- **Complete Quantum Gate Set**:
  - *Single-Qubit*: $H, X, Y, Z, S, T, R_x, R_y, R_z, P, U$
  - *Multi-Qubit*: $CX/CNOT, CZ, SWAP, CP, CCX/Toffoli, CSWAP/Fredkin$
  - *Custom Gates*: User-defined arbitrary $2 \times 2$ unitary matrices ($\mathbf{U}^\dagger \mathbf{U} = \mathbf{I}$).
- **State Analysis & Measurement**:
  - Exact complex statevector amplitudes $c_i \in \mathbb{C}$
  - Monte Carlo shot-based measurement sampling (100 to 8192+ shots)
  - Operator expectation values $\langle \psi | \hat{O} | \psi \rangle$ (e.g. Pauli-$\hat{Z}$)
- **ASCII/Unicode Terminal Circuit Drawer**: Instant formatted circuit diagrams rendered directly in terminal output.
- **OpenQASM 2.0 & JSON Serialization**: Export and parse circuits to/from OpenQASM 2.0 specification and JSON schemas.
- **Quantum Algorithms Suite**: Pre-built implementations for Bell State ($|\Phi^+\rangle$), GHZ State, Quantum Fourier Transform (QFT), Grover's Search Algorithm, and Quantum Teleportation.
- **Quantum Image Processing (QIP)**:
  - *FRQI (Flexible Representation of Quantum Images)*: Encodes pixel grayscale values $\theta_i$ into quantum statevector amplitudes.
  - *Quantum Hadamard Edge Detection*: Extracts high-frequency spatial boundary edges in parallel $O(1)$ gate time.
  - *Quantum Color Inversion*: Inverts pixel brightness (black $\leftrightarrow$ white) via Pauli-$X$ operations on the color qubit.

### 2. `quantum_vis` (Web Circuit & Image Studio)
- **Responsive Web Studio** ([`vis/index.html`](file:///d:/quantum_cpp/vis/index.html)): Glassmorphism dark UI for desktop, tablet, and mobile.
- **Vector SVG Circuit Renderer**: Interactive circuit canvas with active step-by-step execution markers.
- **3D/2D Bloch Sphere Visualizer**: Subsystem spherical vector orientation $(\theta, \phi)$ and expectation values $(\langle X \rangle, \langle Y \rangle, \langle Z \rangle)$.
- **Quantum Image Studio** ([`vis/imaging.html`](file:///d:/quantum_cpp/vis/imaging.html)):
  - Upload any classical image (`PNG`, `JPG`, `BMP`) from disk.
  - Select resolution from $4 \times 4$ (16 pixels) up to $64 \times 64$ (4096 pixels, 13 qubits).
  - Parallel 4-panel comparison grid (Original Image $\to$ Quantum FRQI State $\to$ Quantum Processed Image $\to$ Reconstructed Classical Image from measurement shots).

---

## 📁 Repository Structure

```
quantum_cpp/
├── CMakeLists.txt              # CMake build configuration
├── README.md                   # Official documentation
├── include/quantum/
│   ├── types.hpp               # Complex math, StateVector & Matrix primitives
│   ├── gates.hpp               # Gate definitions (H, X, Y, Z, S, T, Rx, Ry, Rz, U, CX, CZ, SWAP, CCX)
│   ├── circuit.hpp             # Circuit container, gate registry, measurement definitions
│   ├── simulator.hpp           # High-performance bit-manipulation StateVector Simulator
│   ├── drawer.hpp              # ASCII & Unicode terminal circuit rendering engine
│   ├── qasm.hpp                # OpenQASM 2.0 parser & exporter
│   ├── algorithms.hpp          # Standard quantum algorithms (Bell, GHZ, QFT, Grover, Teleportation)
│   └── qip.hpp                 # Quantum Image Processing (FRQI, Edge Detection, Color Inversion)
├── src/                        # C++ Implementation files
│   ├── circuit.cpp
│   ├── simulator.cpp
│   ├── drawer.cpp
│   ├── qasm.cpp
│   ├── algorithms.cpp
│   └── qip.cpp
├── demo/                       # Modular Feature Demonstrations
│   ├── first.cpp               # All-in-one comprehensive demonstration
│   ├── 01_gates_and_custom_matrix.cpp
│   ├── 02_statevector_simulator.cpp
│   ├── 03_grovers_search.cpp
│   ├── 04_quantum_fourier_transform.cpp
│   ├── 05_quantum_teleportation.cpp
│   └── 06_quantum_image_processing.cpp
├── tests/                      # Verification Test Suite
│   └── test_quantum.cpp
└── vis/                        # Web Circuit & Image Visualization Package
    ├── index.html              # Interactive Quantum Circuit Studio
    ├── imaging.html            # Quantum Image Processing Studio
    ├── style.css               # Responsive Cyberpunk CSS Design System
    └── js/
        ├── circuit_renderer.js # Vector SVG circuit diagram renderer
        ├── bloch_sphere.js     # 3D/2D Bloch sphere visualizer
        ├── state_inspector.js  # Statevector & Shot Simulator engine
        ├── app.js              # Circuit studio state controller
        └── quantum_image_studio.js # QIP 2D image converter & visualizer
```

---

## 📐 Mathematical & Algorithmic Foundations

### 1. Statevector Representation
An $N$-qubit quantum system is represented by a $2^N$-dimensional complex vector $|\psi\rangle \in \mathbb{C}^{2^N}$:
$$|\psi\rangle = \sum_{i=0}^{2^N-1} c_i |i\rangle \quad \text{where} \quad \sum_{i=0}^{2^N-1} |c_i|^2 = 1$$

### 2. Fast Bitwise Gate Execution
Single-qubit gate $U = \begin{pmatrix} u_{00} & u_{01} \\ u_{10} & u_{11} \end{pmatrix}$ applied to target qubit $t$:
For every basis index $i$ where bit $t$ is $0$:
$$i_0 = i, \quad i_1 = i \lor (1 \ll t)$$
$$\begin{pmatrix} c_{i_0} \\ c_{i_1} \end{pmatrix} \leftarrow \begin{pmatrix} u_{00} & u_{01} \\ u_{10} & u_{11} \end{pmatrix} \begin{pmatrix} c_{i_0} \\ c_{i_1} \end{pmatrix}$$

### 3. FRQI Quantum Image Encoding
Flexible Representation of Quantum Images (FRQI) encodes pixel grayscale values $\theta_i = \frac{I_i}{255} \frac{\pi}{2}$ using controlled rotations on color qubit $q_0$:
$$|\Psi_{\text{FRQI}}\rangle = \frac{1}{2^n} \sum_{i=0}^{2^{2n}-1} \left(\cos\theta_i |0\rangle + \sin\theta_i |1\rangle\right) |i\rangle$$

---

## 🛠️ Installation & Building

### Prerequisites
- C++17 compatible compiler (`g++`, `clang++`, or MSVC)
- CMake 3.14+

---

### Command Prompt (`cmd.exe`)

```cmd
:: 1. Add MinGW/ucrt64 compiler binaries to PATH
set PATH=C:\msys64\ucrt64\bin;%PATH%

:: 2. Configure & Build with CMake
cmake -G "MinGW Makefiles" -B build -S .
cmake --build build

:: 3. Run Unit Tests
build\test_quantum.exe

:: 4. Run Modular Demos
build\demo_01.exe
build\demo_02.exe
build\demo_03.exe
build\demo_04.exe
build\demo_05.exe
build\demo_06.exe
```

---

### PowerShell

```powershell
# 1. Add MinGW/ucrt64 compiler binaries to PATH
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH

# 2. Configure & Build with CMake
cmake -G "MinGW Makefiles" -B build -S .
cmake --build build

# 3. Run Unit Tests
.\build\test_quantum.exe

# 4. Run Modular Demos
.\build\demo_01.exe
.\build\demo_02.exe
.\build\demo_03.exe
.\build\demo_04.exe
.\build\demo_05.exe
.\build\demo_06.exe
```

---

## 💻 Code Examples

### 1. Quantum Gates & Custom Unitaries ([`demo/01_gates_and_custom_matrix.cpp`](file:///d:/quantum_cpp/demo/01_gates_and_custom_matrix.cpp))

```cpp
#include "quantum/circuit.hpp"
#include "quantum/drawer.hpp"
#include "quantum/qasm.hpp"
#include <iostream>

int main() {
    quantum::Circuit qc(3, 3);

    // Apply gates
    qc.h(0);          // Hadamard
    qc.x(1);          // Pauli-X
    qc.rx(2, 1.57);   // Rx rotation
    qc.cx(0, 1);      // CNOT
    qc.ccx(0, 1, 2);  // Toffoli

    // Custom 1-qubit Unitary Matrix (sqrt(X) Root-NOT gate)
    quantum::Complex inv2(0.5, 0.5);
    quantum::Complex inv2_neg(0.5, -0.5);
    quantum::Matrix sqrtX = { {inv2, inv2_neg}, {inv2_neg, inv2} };
    qc.custom("sqrtX", {0}, sqrtX);

    qc.measure_all();

    // Render ASCII circuit diagram in console
    std::cout << quantum::CircuitDrawer::draw(qc);
    return 0;
}
```

---

### 2. StateVector Simulator & Expectation Values ([`demo/02_statevector_simulator.cpp`](file:///d:/quantum_cpp/demo/02_statevector_simulator.cpp))

```cpp
#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include <iostream>

int main() {
    quantum::Circuit qc(2, 2);
    qc.h(0);
    qc.cx(0, 1);
    qc.measure_all();

    quantum::StateVectorSimulator sim;

    // 1. Calculate Exact StateVector Amplitudes
    quantum::StateVector sv = sim.execute_statevector(qc);
    std::cout << "|00>: " << sv[0] << " (Prob: " << std::norm(sv[0]) * 100 << "%)\n";

    // 2. Monte Carlo Shot Sampling (2048 Shots)
    quantum::SimulationResult res = sim.run(qc, 2048);
    for (const auto& [bitstring, count] : res.counts) {
        std::cout << "State |" << bitstring << "> : " << count << " shots\n";
    }

    // 3. Compute Pauli-Z Expectation Value
    double exp_z = sim.expectation_value(sv, quantum::gates::Z(), {0});
    std::cout << "<Z_0> = " << exp_z << "\n";

    return 0;
}
```

---

### 3. Grover's Quantum Search ([`demo/03_grovers_search.cpp`](file:///d:/quantum_cpp/demo/03_grovers_search.cpp))

```cpp
#include "quantum/circuit.hpp"
#include "quantum/simulator.hpp"
#include "quantum/algorithms.hpp"
#include <iostream>

int main() {
    // Search for target state |101> (5) on 3 qubits
    size_t target_state = 5;
    quantum::Circuit grover = quantum::algorithms::grovers_search(3, target_state);

    quantum::StateVectorSimulator sim;
    quantum::SimulationResult res = sim.run(grover, 1000);

    for (const auto& [state, count] : res.counts) {
        std::cout << "State |" << state << "> : " << count << " shots"
                  << (state == "101" ? " <-- TARGET AMPLIFIED!" : "") << "\n";
    }

    return 0;
}
```

---

### 4. Quantum Image Processing ([`demo/06_quantum_image_processing.cpp`](file:///d:/quantum_cpp/demo/06_quantum_image_processing.cpp))

```cpp
#include "quantum/circuit.hpp"
#include "quantum/qip.hpp"
#include "quantum/drawer.hpp"
#include <iostream>
#include <vector>

int main() {
    // Define 2x2 Grayscale Pixel Angles
    std::vector<double> pixel_angles = { 0.0, 0.785, 1.57, 0.523 };

    // 1. Encode FRQI Quantum Image Circuit
    quantum::Circuit frqi = quantum::qip::encode_frqi(pixel_angles, 2, 2);

    // 2. Quantum Image Edge Detection Circuit
    quantum::Circuit edge = quantum::qip::quantum_edge_detection(pixel_angles, 2, 2);

    // Print ASCII diagram
    std::cout << quantum::CircuitDrawer::draw(frqi);
    return 0;
}
```

---

## 🌐 Web Visualization Studio Guide

### 1. Quantum Circuit Studio ([`vis/index.html`](file:///d:/quantum_cpp/vis/index.html))
- Open [`vis/index.html`](file:///d:/quantum_cpp/vis/index.html) in your browser.
- Running any demo executable automatically generates a JSON export file inside `vis/` (e.g. `vis/03_grover.json`).
- Click **Import Code** $\to$ Paste the JSON text $\to$ Click **Load & Visualize** to inspect:
  - **Interactive SVG Circuit**: Drag and step forward/backward through gates.
  - **3D Bloch Sphere**: View target qubit projection vectors $(\theta, \phi)$.
  - **Shot Histogram**: Sample Monte Carlo measurement shots live in browser!

### 2. Quantum Image Studio ([`vis/imaging.html`](file:///d:/quantum_cpp/vis/imaging.html))
- Open [`vis/imaging.html`](file:///d:/quantum_cpp/vis/imaging.html) in your browser.
- Upload any image (`PNG`, `JPG`, `BMP`) from disk.
- Select Quantum Grid Resolution ($4 \times 4$ up to $64 \times 64$).
- Apply Quantum Image Algorithms (Edge Detection, Color Inversion, Binarization).
- Reconstruct classical images from 100, 1024, or 8192 Monte Carlo measurement shots!

---

## 📜 License

This project is open-source and available under the [MIT License](LICENSE).

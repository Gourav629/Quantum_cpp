cmake_minimum_required(VERSION 3.14)
project(quantum_cpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Quantum Library Source Files
set(QUANTUM_SOURCES
    src/circuit.cpp
    src/simulator.cpp
    src/drawer.cpp
    src/qasm.cpp
    src/algorithms.cpp
    src/qip.cpp
)

# Shared/Static Library
add_library(quantum_core STATIC ${QUANTUM_SOURCES})

# Executable Demos
add_executable(quantum_demo examples/main.cpp)
target_link_libraries(quantum_demo PRIVATE quantum_core)

# Modular Demo Folder Executables
add_executable(demo_first demo/first.cpp)
target_link_libraries(demo_first PRIVATE quantum_core)

add_executable(demo_01 demo/01_gates_and_custom_matrix.cpp)
target_link_libraries(demo_01 PRIVATE quantum_core)

add_executable(demo_02 demo/02_statevector_simulator.cpp)
target_link_libraries(demo_02 PRIVATE quantum_core)

add_executable(demo_03 demo/03_grovers_search.cpp)
target_link_libraries(demo_03 PRIVATE quantum_core)

add_executable(demo_04 demo/04_quantum_fourier_transform.cpp)
target_link_libraries(demo_04 PRIVATE quantum_core)

add_executable(demo_05 demo/05_quantum_teleportation.cpp)
target_link_libraries(demo_05 PRIVATE quantum_core)

add_executable(demo_06 demo/06_quantum_image_processing.cpp)
target_link_libraries(demo_06 PRIVATE quantum_core)

# Executable Unit Tests
add_executable(test_quantum tests/test_quantum.cpp)
target_link_libraries(test_quantum PRIVATE quantum_core)

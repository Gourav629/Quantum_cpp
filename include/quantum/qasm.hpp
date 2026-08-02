#ifndef QUANTUM_QASM_HPP
#define QUANTUM_QASM_HPP

#include "circuit.hpp"
#include <string>

namespace quantum {

class QASMExporter {
public:
    // Export circuit to OpenQASM 2.0 string
    static std::string to_qasm(const Circuit& circuit);

    // Export circuit to JSON string format for visualization tools
    static std::string to_json(const Circuit& circuit);

    // Parse simple QASM 2.0 back into Circuit object
    static Circuit from_qasm(const std::string& qasm_str);
};

} // namespace quantum

#endif // QUANTUM_QASM_HPP

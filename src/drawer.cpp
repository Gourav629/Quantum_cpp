#include "quantum/drawer.hpp"
#include <vector>
#include <sstream>
#include <algorithm>
#include <iomanip>

namespace quantum {

std::string CircuitDrawer::draw(const Circuit& circuit, bool use_unicode) {
    size_t num_qubits = circuit.num_qubits();
    size_t num_clbits = circuit.num_clbits();

    std::vector<std::string> lines(num_qubits + (num_clbits > 0 ? 1 : 0));

    // Qubit headers
    for (size_t q = 0; q < num_qubits; ++q) {
        std::ostringstream ss;
        ss << "q_" << q << ": ";
        lines[q] = ss.str();
    }
    if (num_clbits > 0) {
        std::ostringstream ss;
        ss << "c:   ";
        lines[num_qubits] = ss.str();
    }

    std::string line_char = use_unicode ? "─" : "-";
    std::string double_line = use_unicode ? "═" : "=";

    for (const auto& op : circuit.operations()) {
        size_t min_q = num_qubits;
        size_t max_q = 0;

        for (size_t q : op.targets) {
            min_q = std::min(min_q, q);
            max_q = std::max(max_q, q);
        }
        for (size_t q : op.controls) {
            min_q = std::min(min_q, q);
            max_q = std::max(max_q, q);
        }

        if (min_q > max_q) { min_q = 0; max_q = 0; }

        // Determine symbol for each qubit line
        std::vector<std::string> col(num_qubits, line_char + line_char);

        if (op.type == GateType::MEASURE) {
            col[op.targets[0]] = "[M]";
        } else if (op.type == GateType::BARRIER) {
            for (size_t q : op.targets) col[q] = " ║ ";
        } else if (op.controls.empty()) {
            std::string label = "[" + op.name + "]";
            for (size_t q : op.targets) {
                col[q] = label;
            }
        } else {
            // Controlled gate
            for (size_t q : op.controls) {
                col[q] = use_unicode ? "─■─" : "-*-";
            }
            for (size_t q : op.targets) {
                if (op.name == "cx") col[q] = use_unicode ? "─⊕─" : "-+-";
                else col[q] = "[" + op.name + "]";
            }
            // Vertical wire connectors between min_q and max_q
            for (size_t q = min_q + 1; q < max_q; ++q) {
                if (std::find(op.targets.begin(), op.targets.end(), q) == op.targets.end() &&
                    std::find(op.controls.begin(), op.controls.end(), q) == op.controls.end()) {
                    col[q] = use_unicode ? "─│─" : "-|-";
                }
            }
        }

        // Find max width of this column
        size_t max_w = 0;
        for (size_t q = 0; q < num_qubits; ++q) {
            max_w = std::max(max_w, col[q].length());
        }

        // Pad & append to lines
        for (size_t q = 0; q < num_qubits; ++q) {
            lines[q] += line_char;
            lines[q] += col[q];
            lines[q] += line_char;
        }

        if (num_clbits > 0) {
            lines[num_qubits] += double_line;
            for (size_t w = 0; w < max_w; ++w) lines[num_qubits] += double_line;
            lines[num_qubits] += double_line;
        }
    }

    // End of line padding
    for (size_t q = 0; q < num_qubits; ++q) lines[q] += line_char;
    if (num_clbits > 0) lines[num_qubits] += double_line;

    std::ostringstream result;
    for (size_t i = 0; i < lines.size(); ++i) {
        result << lines[i] << "\n";
    }

    return result.str();
}

} // namespace quantum

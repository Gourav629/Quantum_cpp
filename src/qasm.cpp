#include "quantum/qasm.hpp"
#include <sstream>
#include <iomanip>
#include <algorithm>

namespace quantum {

std::string QASMExporter::to_qasm(const Circuit& circuit) {
    std::ostringstream ss;
    ss << "OPENQASM 2.0;\n";
    ss << "include \"qelib1.inc\";\n\n";
    ss << "qreg q[" << circuit.num_qubits() << "];\n";
    ss << "creg c[" << circuit.num_clbits() << "];\n\n";

    for (const auto& op : circuit.operations()) {
        if (op.type == GateType::MEASURE) {
            ss << "measure q[" << op.targets[0] << "] -> c[" << op.classical_bit << "];\n";
        } else if (op.type == GateType::BARRIER) {
            ss << "barrier q;\n";
        } else if (op.type == GateType::CX) {
            ss << "cx q[" << op.controls[0] << "], q[" << op.targets[0] << "];\n";
        } else if (op.type == GateType::CZ) {
            ss << "cz q[" << op.controls[0] << "], q[" << op.targets[0] << "];\n";
        } else if (op.type == GateType::SWAP) {
            ss << "swap q[" << op.targets[0] << "], q[" << op.targets[1] << "];\n";
        } else if (op.type == GateType::CCX) {
            ss << "ccx q[" << op.controls[0] << "], q[" << op.controls[1] << "], q[" << op.targets[0] << "];\n";
        } else if (!op.params.empty()) {
            ss << op.name << "(";
            for (size_t p = 0; p < op.params.size(); ++p) {
                ss << op.params[p] << (p + 1 < op.params.size() ? ", " : "");
            }
            ss << ") ";
            if (!op.controls.empty()) {
                ss << "q[" << op.controls[0] << "], ";
            }
            ss << "q[" << op.targets[0] << "];\n";
        } else {
            ss << op.name << " q[" << op.targets[0] << "];\n";
        }
    }

    return ss.str();
}

std::string QASMExporter::to_json(const Circuit& circuit) {
    std::ostringstream ss;
    ss << "{\n";
    ss << "  \"num_qubits\": " << circuit.num_qubits() << ",\n";
    ss << "  \"num_clbits\": " << circuit.num_clbits() << ",\n";
    ss << "  \"operations\": [\n";

    const auto& ops = circuit.operations();
    for (size_t i = 0; i < ops.size(); ++i) {
        const auto& op = ops[i];
        ss << "    {\n";
        ss << "      \"type\": \"" << op.name << "\",\n";
        ss << "      \"targets\": [";
        for (size_t t = 0; t < op.targets.size(); ++t) {
            ss << op.targets[t] << (t + 1 < op.targets.size() ? ", " : "");
        }
        ss << "],\n";

        ss << "      \"controls\": [";
        for (size_t c = 0; c < op.controls.size(); ++c) {
            ss << op.controls[c] << (c + 1 < op.controls.size() ? ", " : "");
        }
        ss << "],\n";

        ss << "      \"params\": [";
        for (size_t p = 0; p < op.params.size(); ++p) {
            ss << op.params[p] << (p + 1 < op.params.size() ? ", " : "");
        }
        ss << "]\n";
        ss << "    }" << (i + 1 < ops.size() ? "," : "") << "\n";
    }

    ss << "  ]\n";
    ss << "}\n";
    return ss.str();
}

Circuit QASMExporter::from_qasm(const std::string& qasm_str) {
    std::istringstream iss(qasm_str);
    std::string line;
    size_t num_qubits = 2;
    size_t num_clbits = 2;

    std::vector<std::string> lines;
    while (std::getline(iss, line)) {
        // Strip comments and whitespace
        size_t comment_pos = line.find("//");
        if (comment_pos != std::string::npos) line = line.substr(0, comment_pos);
        if (line.find("qreg") != std::string::npos) {
            size_t open_b = line.find('[');
            size_t close_b = line.find(']');
            if (open_b != std::string::npos && close_b != std::string::npos) {
                num_qubits = std::stoul(line.substr(open_b + 1, close_b - open_b - 1));
            }
        }
        if (line.find("creg") != std::string::npos) {
            size_t open_b = line.find('[');
            size_t close_b = line.find(']');
            if (open_b != std::string::npos && close_b != std::string::npos) {
                num_clbits = std::stoul(line.substr(open_b + 1, close_b - open_b - 1));
            }
        }
        lines.push_back(line);
    }

    Circuit qc(num_qubits, num_clbits);

    for (const auto& l : lines) {
        if (l.find("h q[") != std::string::npos) {
            size_t q = std::stoul(l.substr(l.find('[') + 1));
            qc.h(q);
        } else if (l.find("x q[") != std::string::npos) {
            size_t q = std::stoul(l.substr(l.find('[') + 1));
            qc.x(q);
        } else if (l.find("y q[") != std::string::npos) {
            size_t q = std::stoul(l.substr(l.find('[') + 1));
            qc.y(q);
        } else if (l.find("z q[") != std::string::npos) {
            size_t q = std::stoul(l.substr(l.find('[') + 1));
            qc.z(q);
        } else if (l.find("s q[") != std::string::npos) {
            size_t q = std::stoul(l.substr(l.find('[') + 1));
            qc.s(q);
        } else if (l.find("t q[") != std::string::npos) {
            size_t q = std::stoul(l.substr(l.find('[') + 1));
            qc.t(q);
        } else if (l.find("cx q[") != std::string::npos) {
            size_t pos1 = l.find('[');
            size_t pos2 = l.find(']', pos1);
            size_t pos3 = l.find('[', pos2);
            size_t c = std::stoul(l.substr(pos1 + 1, pos2 - pos1 - 1));
            size_t t = std::stoul(l.substr(pos3 + 1));
            qc.cx(c, t);
        }
    }

    return qc;
}

} // namespace quantum

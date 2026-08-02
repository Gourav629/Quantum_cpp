#include "quantum/circuit.hpp"
#include <algorithm>
#include <map>

namespace quantum {

Circuit::Circuit(size_t num_qubits, size_t num_clbits)
    : num_qubits_(num_qubits), num_clbits_(num_clbits == 0 ? num_qubits : num_clbits) {}

Circuit& Circuit::h(size_t target) {
    operations_.push_back({GateType::H, "h", {target}, {}, {}, gates::H()});
    return *this;
}

Circuit& Circuit::x(size_t target) {
    operations_.push_back({GateType::X, "x", {target}, {}, {}, gates::X()});
    return *this;
}

Circuit& Circuit::y(size_t target) {
    operations_.push_back({GateType::Y, "y", {target}, {}, {}, gates::Y()});
    return *this;
}

Circuit& Circuit::z(size_t target) {
    operations_.push_back({GateType::Z, "z", {target}, {}, {}, gates::Z()});
    return *this;
}

Circuit& Circuit::s(size_t target) {
    operations_.push_back({GateType::S, "s", {target}, {}, {}, gates::S()});
    return *this;
}

Circuit& Circuit::sdg(size_t target) {
    operations_.push_back({GateType::Sdg, "sdg", {target}, {}, {}, gates::S_dagger()});
    return *this;
}

Circuit& Circuit::t(size_t target) {
    operations_.push_back({GateType::T, "t", {target}, {}, {}, gates::T()});
    return *this;
}

Circuit& Circuit::tdg(size_t target) {
    operations_.push_back({GateType::Tdg, "tdg", {target}, {}, {}, gates::T_dagger()});
    return *this;
}

Circuit& Circuit::rx(size_t target, double theta) {
    operations_.push_back({GateType::Rx, "rx", {target}, {}, {theta}, gates::Rx(theta)});
    return *this;
}

Circuit& Circuit::ry(size_t target, double theta) {
    operations_.push_back({GateType::Ry, "ry", {target}, {}, {theta}, gates::Ry(theta)});
    return *this;
}

Circuit& Circuit::rz(size_t target, double theta) {
    operations_.push_back({GateType::Rz, "rz", {target}, {}, {theta}, gates::Rz(theta)});
    return *this;
}

Circuit& Circuit::p(size_t target, double theta) {
    operations_.push_back({GateType::P, "p", {target}, {}, {theta}, gates::P(theta)});
    return *this;
}

Circuit& Circuit::u(size_t target, double theta, double phi, double lambda) {
    operations_.push_back({GateType::U, "u", {target}, {}, {theta, phi, lambda}, gates::U(theta, phi, lambda)});
    return *this;
}

Circuit& Circuit::cx(size_t control, size_t target) {
    operations_.push_back({GateType::CX, "cx", {target}, {control}, {}, gates::CX()});
    return *this;
}

Circuit& Circuit::cz(size_t control, size_t target) {
    operations_.push_back({GateType::CZ, "cz", {target}, {control}, {}, gates::CZ()});
    return *this;
}

Circuit& Circuit::swap(size_t q1, size_t q2) {
    operations_.push_back({GateType::SWAP, "swap", {q1, q2}, {}, {}, gates::SWAP()});
    return *this;
}

Circuit& Circuit::cp(size_t control, size_t target, double theta) {
    operations_.push_back({GateType::CP, "cp", {target}, {control}, {theta}, gates::CP(theta)});
    return *this;
}

Circuit& Circuit::ccx(size_t control1, size_t control2, size_t target) {
    operations_.push_back({GateType::CCX, "ccx", {target}, {control1, control2}, {}, gates::CCX()});
    return *this;
}

Circuit& Circuit::cswap(size_t control, size_t q1, size_t q2) {
    operations_.push_back({GateType::CSWAP, "cswap", {q1, q2}, {control}, {}, gates::CSWAP()});
    return *this;
}

Circuit& Circuit::custom(const std::string& name, const std::vector<size_t>& qubits, const Matrix& mat) {
    operations_.push_back({GateType::CUSTOM, name, qubits, {}, {}, mat});
    return *this;
}

Circuit& Circuit::measure(size_t target, size_t clbit) {
    GateOp op;
    op.type = GateType::MEASURE;
    op.name = "measure";
    op.targets = {target};
    op.classical_bit = clbit;
    operations_.push_back(op);
    return *this;
}

Circuit& Circuit::measure_all() {
    for (size_t i = 0; i < num_qubits_; ++i) {
        measure(i, i);
    }
    return *this;
}

Circuit& Circuit::barrier(const std::vector<size_t>& qubits) {
    GateOp op;
    op.type = GateType::BARRIER;
    op.name = "barrier";
    if (qubits.empty()) {
        for (size_t i = 0; i < num_qubits_; ++i) op.targets.push_back(i);
    } else {
        op.targets = qubits;
    }
    operations_.push_back(op);
    return *this;
}

size_t Circuit::depth() const {
    std::vector<size_t> qubit_depths(num_qubits_, 0);
    for (const auto& op : operations_) {
        size_t max_d = 0;
        for (size_t q : op.targets) max_d = std::max(max_d, qubit_depths[q]);
        for (size_t q : op.controls) max_d = std::max(max_d, qubit_depths[q]);

        size_t next_d = max_d + 1;
        for (size_t q : op.targets) qubit_depths[q] = next_d;
        for (size_t q : op.controls) qubit_depths[q] = next_d;
    }
    size_t d = 0;
    for (size_t dep : qubit_depths) d = std::max(d, dep);
    return d;
}

} // namespace quantum

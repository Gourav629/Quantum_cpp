#ifndef QUANTUM_CIRCUIT_HPP
#define QUANTUM_CIRCUIT_HPP

#include "types.hpp"
#include "gates.hpp"
#include <vector>
#include <string>
#include <memory>

namespace quantum {

enum class GateType {
    H, X, Y, Z, S, Sdg, T, Tdg,
    Rx, Ry, Rz, P, U,
    CX, CZ, SWAP, CP,
    CCX, CSWAP,
    CUSTOM, MEASURE, BARRIER
};

struct GateOp {
    GateType type;
    std::string name;
    std::vector<size_t> targets;
    std::vector<size_t> controls;
    std::vector<double> params;
    Matrix matrix;
    size_t classical_bit = 0;
};

class Circuit {
public:
    explicit Circuit(size_t num_qubits, size_t num_clbits = 0);

    // Single-qubit gates
    Circuit& h(size_t target);
    Circuit& x(size_t target);
    Circuit& y(size_t target);
    Circuit& z(size_t target);
    Circuit& s(size_t target);
    Circuit& sdg(size_t target);
    Circuit& t(size_t target);
    Circuit& tdg(size_t target);

    // Parametric single-qubit gates
    Circuit& rx(size_t target, double theta);
    Circuit& ry(size_t target, double theta);
    Circuit& rz(size_t target, double theta);
    Circuit& p(size_t target, double theta);
    Circuit& u(size_t target, double theta, double phi, double lambda);

    // Two-qubit gates
    Circuit& cx(size_t control, size_t target);
    Circuit& cz(size_t control, size_t target);
    Circuit& swap(size_t q1, size_t q2);
    Circuit& cp(size_t control, size_t target, double theta);

    // Three-qubit gates
    Circuit& ccx(size_t control1, size_t control2, size_t target);
    Circuit& cswap(size_t control, size_t q1, size_t q2);

    // Custom unitary gate
    Circuit& custom(const std::string& name, const std::vector<size_t>& qubits, const Matrix& mat);

    // Measurement & Utilities
    Circuit& measure(size_t target, size_t clbit);
    Circuit& measure_all();
    Circuit& barrier(const std::vector<size_t>& qubits = {});

    // Metadata & Queries
    size_t num_qubits() const { return num_qubits_; }
    size_t num_clbits() const { return num_clbits_; }
    size_t gate_count() const { return operations_.size(); }
    size_t depth() const;
    const std::vector<GateOp>& operations() const { return operations_; }

private:
    size_t num_qubits_;
    size_t num_clbits_;
    std::vector<GateOp> operations_;
};

} // namespace quantum

#endif // QUANTUM_CIRCUIT_HPP

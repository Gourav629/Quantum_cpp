#ifndef QUANTUM_DRAWER_HPP
#define QUANTUM_DRAWER_HPP

#include "circuit.hpp"
#include <string>

namespace quantum {

class CircuitDrawer {
public:
    static std::string draw(const Circuit& circuit, bool use_unicode = true);
};

} // namespace quantum

#endif // QUANTUM_DRAWER_HPP

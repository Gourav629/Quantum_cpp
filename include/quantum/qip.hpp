#ifndef QUANTUM_QIP_HPP
#define QUANTUM_QIP_HPP

#include "circuit.hpp"
#include <vector>

namespace quantum {
namespace qip {

// Flexible Representation of Quantum Images (FRQI)
// Encodes pixel grayscale intensity angles theta_i into quantum state:
// |I> = 1/2^n sum_{i=0}^{2^{2n}-1} (cos(theta_i)|0> + sin(theta_i)|1>) |i>
Circuit encode_frqi(const std::vector<double>& pixel_angles, size_t width, size_t height);

// Quantum Image Edge Detection using Hadamard Quantum Permutations
Circuit quantum_edge_detection(const std::vector<double>& pixel_angles, size_t width, size_t height);

// Quantum Image Color / Intensity Inversion
Circuit quantum_image_inversion(const std::vector<double>& pixel_angles, size_t width, size_t height);

} // namespace qip
} // namespace quantum

#endif // QUANTUM_QIP_HPP

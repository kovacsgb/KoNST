#include "reconstruction.hpp"

void PiecewiseConstant::reconstruct(const std::vector<Quantity>& stencil, Quantity& UL, Quantity& UR) {
    UL = stencil[0];
    UR = stencil[0];
}

void MUSCL::reconstruct(const std::vector<Quantity>& stencil, Quantity& UL, Quantity& UR) {
    // Placeholder: simple average
    UL = stencil[0];
    UR = stencil[1];
}
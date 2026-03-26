#include "numerical_flux.hpp"

Upwind::Upwind(EquationSystem1D& eq) : eq(eq) {}

void Upwind::computeFlux(const Quantity& UL, const Quantity& UR, Quantity& F) {
    Quantity velL(1);
    eq.compute_velocity(UL, velL);
    if (velL[0] > 0) {
        eq.compute_flux(UL, F);
    } else {
        eq.compute_flux(UR, F);
    }
}

Rusanov::Rusanov(EquationSystem1D& eq) : eq(eq) {}

void Rusanov::computeFlux(const Quantity& UL, const Quantity& UR, Quantity& F) {
    Quantity FL(F.size()), FR(F.size()), velL(1), velR(1);
    eq.compute_flux(UL, FL);
    eq.compute_flux(UR, FR);
    eq.compute_velocity(UL, velL);
    eq.compute_velocity(UR, velR);
    double lambda = std::max(std::abs(velL[0]), std::abs(velR[0]));
    for(size_t k = 0; k < F.size(); ++k) {
        F[k] = 0.5 * (FL[k] + FR[k]) - 0.5 * lambda * (UR[k] - UL[k]);
    }
}
#include "hyperbolic_solver.hpp"

HyperbolicSolver::~HyperbolicSolver() {}

void UpwindMethod::operator()(Quantity& Flux, std::span<size_t> indices)
{
    // placeholder: not used in main scenario because upwind is in numerical_flux
}

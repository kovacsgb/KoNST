#include "function.hpp"
#include <cmath>


void LinearAdvection1D::compute_flux(const Quantity& U, Quantity& result)
{
    result[0] = U[0] * advection_speed;
}

void LinearAdvection1D::compute_velocity(const Quantity& U, Quantity& result)
{
    result[0] = advection_speed;
}

void Euler1D::compute_flux(const Quantity& U, Quantity& result)
{
    double rho = U[0];
    double rhou = U[1];
    double E = U[2];
    double u = rhou / rho;
    double p = (gamma - 1.0) * (E - 0.5 * rhou * u);
    result[0] = rhou;
    result[1] = rhou * u + p;
    result[2] = (E + p) * u;
}

void Euler1D::compute_velocity(const Quantity& U, Quantity& result)
{
    double rho = U[0];
    double rhou = U[1];
    double E = U[2];
    double u = rhou / rho;
    double p = (gamma - 1.0) * (E - 0.5 * rhou * u);
    double c = sqrt(gamma * p / rho);
    result[0] = fabs(u) + c;
}
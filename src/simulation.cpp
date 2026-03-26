#include "simulation.hpp"
#include <cmath>

void Simulation1D::run() {
    // Initialize U, e.g., for advection: U(0,i) = sin(x)
    for(size_t i = 0; i < U.N(); ++i) {
        double x = grid.getX(i);
        U(0, i) = sin(x);
    }
    TimeIntegrator1D integrator(U, U, op, bc, dt, t0, t_end);
    integrator();
}
#include "time_integrator.hpp"

void TimeIntegrator1D::operator()()
{
    double t = t0;
    StateStorage1D& U = U_old;
    while(t < t_end)
    {
        // dt = cfl.compute(...)
        SSPRK2 rk(U, spatial_op);
        rk.advance(U_new, U, dt);
        U_old = U_new;
        // boundary.apply(U_old, grid); // need grid
        t += dt;
    }
}

StateStorage1D& TimeIntegrator1D::getU() { return U_old; }

void SSPRK2::advance(StateStorage1D& U_np1, const StateStorage1D& U_n, double dt) {
    // u(1) = U_n + dt * L(U_n)
    op.apply(U_n, RHS);
    for(size_t i = 0; i < U_n.N(); ++i) {
        for(size_t k = 0; k < U_n.nvar(); ++k) {
            U_temp(k, i) = U_n(k, i) + dt * RHS(k, i);
        }
    }
    // u_np1 = 0.5 * U_n + 0.5 * u(1) + 0.5 * dt * L(u(1))
    op.apply(U_temp, RHS);
    for(size_t i = 0; i < U_n.N(); ++i) {
        for(size_t k = 0; k < U_n.nvar(); ++k) {
            U_np1(k, i) = 0.5 * U_n(k, i) + 0.5 * U_temp(k, i) + 0.5 * dt * RHS(k, i);
        }
    }
}
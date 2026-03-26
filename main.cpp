#include <iostream>
#include <cmath>
#include "state_storage.hpp"
#include "grid.hpp"
#include "boundary.hpp"
#include "function.hpp"
#include "reconstruction.hpp"
#include "reconstruction_transform.hpp"
#include "numerical_flux.hpp"
#include "interface_workspace.hpp"
#include "interface_flux_kernel.hpp"

int main() {
    // Problem setup
    const size_t N = 10000;
    const size_t N_ghost = 2;
    const size_t nvar = 1;
    const double x0 = -10.0;
    const double x1 = 10.0;
    const double dx = (x1 - x0)/double(N);
    const size_t N_total = N + 2*N_ghost;

    UniformGrid1D grid(N, N_ghost, nvar, dx, x0);
    StateStorage1D U(N_total, nvar);
    StateStorage1D U_new(N_total, nvar);
    StateStorage1D RHS(N_total, nvar);

    // Initial square wave in interior
    for(size_t i = 0; i < N_total; ++i) {
        double x = grid.getX(i);
        double val = (x >= 0.25 && x <= 0.75) ? 1.0 : 0.0;
        U(0,i) = val;
    }

    // Components
    LinearAdvection1D eq(1.0);        // c = 1.0
    PiecewiseConstant recon;
    Identity trans;
    Upwind flux(eq);
    PeriodicBC1D bc;
    InterfaceWorkspace1D ws(3, nvar);
    InterfaceFluxKernel1D kernel(recon, trans, flux);

    const double CFL = 0.25;
    const double dt = CFL * dx / std::abs(1.0);
    const double t_end = 8;
    const size_t nsteps = std::size_t(std::ceil(t_end/dt));

    for(size_t step = 0; step < nsteps; ++step) {
        // boundary on U
        bc.apply(U, grid);

        RHS.zero();

        // compute flux for each internal interface
        for(size_t i = N_ghost; i < N_total - N_ghost; ++i) {
            kernel.computeFlux(ws, U, i);
            for(size_t k = 0; k < nvar; ++k) {
                double f = ws.get_Flux()[k];
                RHS(k, i-1) -= f / dx;
                RHS(k, i)   += f / dx;
            }
        }

        // forward Euler update (interior only)
        for(size_t i = N_ghost; i < N_total - N_ghost; ++i) {
            for(size_t k = 0; k < nvar; ++k) {
                U_new(k, i) = U(k, i) + dt * RHS(k, i);
            }
        }

        // keep ghost values from separate BC pass (they will be updated next loop)
        for(size_t i = 0; i < N_ghost; ++i) {
            U_new(0, i) = U(0, i);
            U_new(0, N_total - 1 - i) = U(0, N_total - 1 - i);
        }

        // swap
        U = U_new;
    }

    // Output interior solution
    std::cout << "x u\n";
    for(size_t i = N_ghost; i < N_total - N_ghost; ++i) {
        std::cout << grid.getX(i) << " " << U(0, i) << "\n";
    }

    return 0;
}

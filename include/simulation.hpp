#pragma once
#include "state_storage.hpp"
#include "grid.hpp"
#include "function.hpp"
#include "reconstruction.hpp"
#include "reconstruction_transform.hpp"
#include "numerical_flux.hpp"
#include "interface_workspace.hpp"
#include "interface_flux_kernel.hpp"
#include "spatial_operator.hpp"
#include "boundary.hpp"
#include "time_integrator.hpp"

class Simulation1D {
private:
    StateStorage1D U;
    UniformGrid1D grid;
    EquationSystem1D& eq;
    Reconstruction1D& recon;
    ReconstructionTransform1D& trans;
    NumericalFlux1D& flux;
    InterfaceWorkspace1D ws;
    InterfaceFluxKernel1D kernel;
    SpatialOperator1D op;
    BoundaryCondition1D& bc;
    double t0, t_end, dt;
public:
    Simulation1D(size_t N, size_t nvar, double dx, double x0, int N_ghost,
                 EquationSystem1D& eq, Reconstruction1D& recon, ReconstructionTransform1D& trans,
                 NumericalFlux1D& flux, BoundaryCondition1D& bc, double dt, double t0, double t_end)
        : U(N + 2 * N_ghost, nvar), grid(N, N_ghost, nvar, dx, x0), eq(eq), recon(recon), trans(trans), flux(flux),
          ws(3, nvar), kernel(recon, trans, flux), op(kernel, ws), bc(bc), dt(dt), t0(t0), t_end(t_end) {}

    void run();
};
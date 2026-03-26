#include "boundary.hpp"

void PeriodicBC1D::apply(StateStorage1D& U, const UniformGrid1D& grid) {
    size_t N_ghost = (U.N() - grid.getN()) / 2; // assuming symmetric
    size_t N_interior = grid.getN();
    for(size_t k = 0; k < U.nvar(); ++k) {
        // Left ghost
        for(size_t g = 0; g < N_ghost; ++g) {
            U(k, g) = U(k, N_interior - N_ghost + g);
        }
        // Right ghost
        for(size_t g = 0; g < N_ghost; ++g) {
            U(k, N_interior + N_ghost + g) = U(k, N_ghost + g);
        }
    }
}

void OutflowBC1D::apply(StateStorage1D& U, const UniformGrid1D& grid) {
    size_t N_ghost = (U.N() - grid.getN()) / 2;
    size_t N_interior = grid.getN();
    for(size_t k = 0; k < U.nvar(); ++k) {
        // Left ghost = left interior
        for(size_t g = 0; g < N_ghost; ++g) {
            U(k, g) = U(k, N_ghost);
        }
        // Right ghost = right interior
        for(size_t g = 0; g < N_ghost; ++g) {
            U(k, N_interior + N_ghost + g) = U(k, N_interior + N_ghost - 1);
        }
    }
}
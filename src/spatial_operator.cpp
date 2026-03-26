#include "spatial_operator.hpp"

SpatialOperator1D::SpatialOperator1D(InterfaceFluxKernel1D& k, InterfaceWorkspace1D& w) : kernel(k), ws(w) {}

void SpatialOperator1D::apply(const StateStorage1D& U, StateStorage1D& RHS) {
    RHS.zero();
    for(size_t i = 1; i < U.N(); ++i) {
        kernel.computeFlux(ws, U, i);
        for(size_t k = 0; k < U.nvar(); ++k) {
            RHS(k, i-1) -= ws.get_Flux()[k];
            RHS(k, i) += ws.get_Flux()[k];
        }
    }
}
#pragma once
#include "state_storage.hpp"
#include "interface_flux_kernel.hpp"
#include "interface_workspace.hpp"

class SpatialOperator1D {
private:
    InterfaceFluxKernel1D& kernel;
    InterfaceWorkspace1D& ws;
public:
    SpatialOperator1D(InterfaceFluxKernel1D& k, InterfaceWorkspace1D& w);
    void apply(const StateStorage1D& U, StateStorage1D& RHS);
};

class GodunovStreamingOperator1D : public SpatialOperator1D {
public:
    using SpatialOperator1D::SpatialOperator1D;
};
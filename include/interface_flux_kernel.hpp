#pragma once
#include "interface_workspace.hpp"
#include "state_storage.hpp"
#include "reconstruction.hpp"
#include "reconstruction_transform.hpp"
#include "numerical_flux.hpp"

class InterfaceFluxKernel1D {
private:
    Reconstruction1D& recon;
    ReconstructionTransform1D& transform;
    NumericalFlux1D& flux;
public:
    InterfaceFluxKernel1D(Reconstruction1D& r, ReconstructionTransform1D& t, NumericalFlux1D& f);
    void computeFlux(InterfaceWorkspace1D& ws, const StateStorage1D& U, size_t i);
};
#include "interface_flux_kernel.hpp"

InterfaceFluxKernel1D::InterfaceFluxKernel1D(Reconstruction1D& r, ReconstructionTransform1D& t, NumericalFlux1D& f)
    : recon(r), transform(t), flux(f) {}

void InterfaceFluxKernel1D::computeFlux(InterfaceWorkspace1D& ws, const StateStorage1D& U, size_t i) {
    // Gather stencil (assume 3-point)
    ws.stencil[0].fetchFrom(U, i-1);
    ws.stencil[1].fetchFrom(U, i);
    ws.stencil[2].fetchFrom(U, i+1);

    // Transform
    for(size_t s = 0; s < ws.stencil.size(); ++s) {
        transform.forward(ws.stencil[s], ws.transformed_stencil[s]);
    }

    // Reconstruct
    recon.reconstruct(ws.transformed_stencil, ws.UL, ws.UR);

    // Inverse transform
    transform.inverse(ws.UL, ws.UL);
    transform.inverse(ws.UR, ws.UR);

    // Compute flux
    flux.computeFlux(ws.UL, ws.UR, ws.Flux);
}
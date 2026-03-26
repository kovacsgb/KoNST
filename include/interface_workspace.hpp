#pragma once
#include "quantity.hpp"
#include <vector>

class InterfaceWorkspace1D {
public:
    std::vector<Quantity> stencil;
    std::vector<Quantity> transformed_stencil;
    Quantity UL, UR, Flux;
    Quantity UCell, WCell;

    InterfaceWorkspace1D(size_t stencil_size, size_t nvar) {
        stencil.resize(stencil_size);
        for(auto& q : stencil) q.resize(nvar);
        transformed_stencil.resize(stencil_size);
        for(auto& q : transformed_stencil) q.resize(nvar);
        UL.resize(nvar);
        UR.resize(nvar);
        Flux.resize(nvar);
        UCell.resize(nvar);
        WCell.resize(nvar);
    }

    Quantity& stencil_at(size_t s) { return stencil[s]; }
    std::vector<Quantity>& get_stencil() { return stencil; }
    Quantity& get_UL() { return UL; }
    Quantity& get_UR() { return UR; }
    Quantity& get_Flux() { return Flux; }
};
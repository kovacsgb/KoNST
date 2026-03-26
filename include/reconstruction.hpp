#pragma once
#include "quantity.hpp"
#include <vector>

class Reconstruction1D {
public:
    virtual void reconstruct(const std::vector<Quantity>& stencil, Quantity& UL, Quantity& UR) = 0;
    virtual ~Reconstruction1D() = default;
};

class PiecewiseConstant : public Reconstruction1D {
public:
    void reconstruct(const std::vector<Quantity>& stencil, Quantity& UL, Quantity& UR) override;
};

class MUSCL : public Reconstruction1D {
public:
    void reconstruct(const std::vector<Quantity>& stencil, Quantity& UL, Quantity& UR) override;
};
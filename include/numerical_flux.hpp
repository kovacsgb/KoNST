#pragma once
#include "quantity.hpp"
#include "function.hpp"
#include <algorithm>

class NumericalFlux1D {
public:
    virtual void computeFlux(const Quantity& UL, const Quantity& UR, Quantity& F) = 0;
    virtual ~NumericalFlux1D() = default;
};

class Upwind : public NumericalFlux1D {
private:
    EquationSystem1D& eq;
public:
    Upwind(EquationSystem1D& eq);
    void computeFlux(const Quantity& UL, const Quantity& UR, Quantity& F) override;
};

class Rusanov : public NumericalFlux1D {
private:
    EquationSystem1D& eq;
public:
    Rusanov(EquationSystem1D& eq);
    void computeFlux(const Quantity& UL, const Quantity& UR, Quantity& F) override;
};
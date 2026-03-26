#pragma once 
#include "grid.hpp"
#include "quantity.hpp"
#include "time_integrator.hpp"

class HyperbolicSolver
{
protected: 
    // TimeIntegratorStep& TimeInt; // removed
    Grid1D& grid;
    EquationSystem1D& eq_system;
public:
    HyperbolicSolver(Grid1D& g, EquationSystem1D& eq) : grid(g), eq_system(eq) {}
    virtual ~HyperbolicSolver() = 0;

    virtual void operator()(Quantity& delta_F, std::span<size_t> indices) = 0;
};


class UpwindMethod : public HyperbolicSolver
{
    public:
    UpwindMethod(Grid1D& g, EquationSystem1D& eq) : HyperbolicSolver(g, eq) {}
    void operator()(Quantity& delta_F,std::span<size_t> indices);
};

class Reconstuction;

class FluxLimiter
{
    public:
    virtual double operator()(Grid1D& mesh, int indices...) = 0;
};




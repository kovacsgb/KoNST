#pragma once 
#include "grid.hpp"
#include "cfl.hpp"
#include "boundary.hpp"
#include "function.hpp"
#include "quantity.hpp"
#include "hyperbolic_solver.hpp"
#include "state_storage.hpp"
#include "spatial_operator.hpp"

class TimeIntegrator1D
{
    private:
        StateStorage1D& U_old;
        StateStorage1D& U_new;
        SpatialOperator1D& spatial_op;
        BoundaryCondition1D& boundary; 
        
        double dt;
        double t0;
        double t_end;
    public:
        TimeIntegrator1D(StateStorage1D& U_old, StateStorage1D& U_new, SpatialOperator1D& spatial_op,
                    BoundaryCondition1D& bound, double dt, double t0, double t_end) :
                    U_old(U_old), U_new(U_new), spatial_op(spatial_op),
                    boundary(bound), dt(dt), t0(t0), t_end(t_end)
                    {}
        void operator()();
        StateStorage1D& getU();
    
};

class SSPRK2 {
private:
    StateStorage1D U_temp;
    StateStorage1D RHS;
    SpatialOperator1D& op;
public:
    SSPRK2(StateStorage1D& U, SpatialOperator1D& op) : U_temp(U.N(), U.nvar()), RHS(U.N(), U.nvar()), op(op) {}
    void advance(StateStorage1D& U_np1, const StateStorage1D& U_n, double dt);
};



#pragma once
#include "grid.hpp"
#include "state_storage.hpp"

class BoundaryCondition1D
{
public:
    virtual void apply(StateStorage1D& U, const UniformGrid1D& grid) = 0;
    virtual ~BoundaryCondition1D() = default;
};

class PeriodicBC1D : public BoundaryCondition1D
{
public:
    void apply(StateStorage1D& U, const UniformGrid1D& grid) override;
};

class OutflowBC1D : public BoundaryCondition1D
{
public:
    void apply(StateStorage1D& U, const UniformGrid1D& grid) override;
};
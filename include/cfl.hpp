#pragma once
#include "grid.hpp"


class CFLCondition
{
public:
    virtual double compute(const Grid1D& grid, double dt) = 0;
};
#pragma once
#include "grid.hpp"
#include "quantity.hpp"


class EquationSystem1D
{
    public:
    virtual void compute_flux(const Quantity& U, Quantity& result)=0;
    virtual void compute_velocity(const Quantity& U, Quantity& result)=0;
    virtual ~EquationSystem1D() = default;
};



class LinearAdvection1D : public EquationSystem1D
{
    private:
        double advection_speed;
    public:
        LinearAdvection1D(double advection_speed) : advection_speed(advection_speed) {}
        void compute_flux(const Quantity& U, Quantity& result) override;
        void compute_velocity(const Quantity& U, Quantity& result) override;
};

class Euler1D : public EquationSystem1D
{
    private:
        double gamma = 1.4;
    public:
        Euler1D(double gamma = 1.4) : gamma(gamma) {}
        void compute_flux(const Quantity& U, Quantity& result) override;
        void compute_velocity(const Quantity& U, Quantity& result) override;
};

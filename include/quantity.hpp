#include <span>
#include <memory>
#include <vector>
#include "state_storage.hpp"
#pragma once
/** \class Quantity
 *  \brief A class that defines an abstract interface for value manipulation
 * 
 *  Every Equation object should define its Quantity that is working on. This
 *  would be nicer with double dispatch, but we want to reduce abstraction o-
 *  verhead without using templates.
 */
struct Quantity
{
    std::vector<double> values;

    Quantity() = default;
    Quantity(size_t nvar) { resize(nvar); }

    virtual double& operator[](size_t n);
    virtual const double& operator[](size_t n) const;
    virtual size_t size();
    virtual ~Quantity() = default;

    virtual void add(const Quantity& first, const Quantity& second);
    virtual void substract(const Quantity& first, const Quantity& second);
    virtual void multiplyByScalar(const Quantity& quantity, const double value);

    void resize(size_t nvar);
    double* data();
    const double* data() const;
    void zero();

    void fetchFrom(const StateStorage1D& U, size_t i);
    void scatterTo(StateStorage1D& U, size_t i) const;

    /*
    virtual Quantity& operator+(const Quantity& other) = 0;
    virtual Quantity& operator-(const Quantity& other) = 0;
    virtual Quantity& operator*(double scalar) = 0;
    virtual Quantity& operator/(double scalar) = 0;*/
};


struct ScalarQuantity : public Quantity
{
    ScalarQuantity() : Quantity()
    {
        this->values.resize(1);
    }
};
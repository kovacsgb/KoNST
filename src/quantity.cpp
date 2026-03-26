#include "quantity.hpp"
#include<algorithm>
#include<ranges>

double& Quantity::operator[](size_t n)
{
    return this->values[n];
}

    
size_t Quantity::size()
{
    return this->values.size();
}

void Quantity::add(const Quantity& first, const Quantity& second)
{
    std::ranges::transform(first.values,second.values,this->values.begin(),[](const double a, const double b)
    {
        return a+b;
    });
}

void Quantity::substract(const Quantity& first, const Quantity& second)
{
    std::ranges::transform(first.values,second.values,this->values.begin(),[](const double a, const double b)
    {
        return a-b;
    });
}
void Quantity::multiplyByScalar(const Quantity& quantity, const double value)
{
std::ranges::transform(quantity.values,this->values.begin(),[value](const double a)
    {
        return a*value;
    });
}

const double& Quantity::operator[](size_t n) const
{
    return this->values[n];
}

void Quantity::fetchFrom(const StateStorage1D& U, size_t i) {
    for(size_t k = 0; k < values.size(); ++k) {
        values[k] = U(k, i);
    }
}

void Quantity::scatterTo(StateStorage1D& U, size_t i) const {
    for(size_t k = 0; k < values.size(); ++k) {
        U(k, i) = values[k];
    }
}

void Quantity::resize(size_t nvar) { values.resize(nvar); }

double* Quantity::data() { return values.data(); }

const double* Quantity::data() const { return values.data(); }

void Quantity::zero() { std::fill(values.begin(), values.end(), 0.0); }
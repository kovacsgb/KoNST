#pragma once
#include <vector>

class StateStorage1D {
private:
    std::vector<double> data_;
    size_t N_; // number of cells (including ghosts?)
    size_t nvar_; // number of variables per cell

public:
    StateStorage1D(size_t N, size_t nvar) : N_(N), nvar_(nvar), data_(N * nvar, 0.0) {}

    void resize(size_t N, size_t nvar);
    double& operator()(size_t k, size_t i);
    double operator()(size_t k, size_t i) const;
    void fill(double value);
    void zero();
    size_t N() const;
    size_t nvar() const;
};
#include "state_storage.hpp"

void StateStorage1D::resize(size_t N, size_t nvar) {
    N_ = N;
    nvar_ = nvar;
    data_.resize(N * nvar);
}

double& StateStorage1D::operator()(size_t k, size_t i) { return data_[k * N_ + i]; }

double StateStorage1D::operator()(size_t k, size_t i) const { return data_[k * N_ + i]; }

void StateStorage1D::fill(double value) { std::fill(data_.begin(), data_.end(), value); }

void StateStorage1D::zero() { fill(0.0); }

size_t StateStorage1D::N() const { return N_; }

size_t StateStorage1D::nvar() const { return nvar_; }
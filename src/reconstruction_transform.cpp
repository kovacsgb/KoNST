#include "reconstruction_transform.hpp"

void Identity::forward(const Quantity& U, Quantity& W) { W = U; }

void Identity::inverse(const Quantity& W, Quantity& U) { U = W; }

void Primitive::forward(const Quantity& U, Quantity& W) {
    double rho = U[0];
    double u = U[1] / rho;
    double E = U[2];
    double p = (1.4 - 1.0) * (E - 0.5 * rho * u * u);
    W[0] = rho;
    W[1] = u;
    W[2] = p;
}

void Primitive::inverse(const Quantity& W, Quantity& U) {
    double rho = W[0];
    double u = W[1];
    double p = W[2];
    double E = p / (1.4 - 1.0) + 0.5 * rho * u * u;
    U[0] = rho;
    U[1] = rho * u;
    U[2] = E;
}
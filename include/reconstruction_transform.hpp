#pragma once
#include "quantity.hpp"

class ReconstructionTransform1D {
public:
    virtual void forward(const Quantity& U, Quantity& W) = 0;
    virtual void inverse(const Quantity& W, Quantity& U) = 0;
    virtual ~ReconstructionTransform1D() = default;
};

class Identity : public ReconstructionTransform1D {
public:
    void forward(const Quantity& U, Quantity& W) override;
    void inverse(const Quantity& W, Quantity& U) override;
};

class Primitive : public ReconstructionTransform1D {
public:
    void forward(const Quantity& U, Quantity& W) override;
    void inverse(const Quantity& W, Quantity& U) override;
};
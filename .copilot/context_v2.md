# CFD Framework Context (v2)

## 1. Objective

Develop a modular 1D finite-volume CFD framework in C++ for:

- comparison of advection schemes,
- evaluation of numerical error vs computational cost,
- controlled experimentation with method combinations.

The focus is on analysis, not maximum performance.

---

## 2. Core Philosophy

### Modular decomposition

Methods are split into components:

- reconstruction
- transformation
- flux computation
- time integration

Each is interchangeable via OOP interfaces.

---

### Semi-discrete formulation

dU/dt = SpatialOperator(U)

Time integration is handled separately.

---

### Streaming interface evaluation

- compute flux per interface on-the-fly
- no global interface state storage
- local stencil gathered per interface
- immediate reconstruction + Riemann solve
- direct RHS accumulation

---

### Data separation

Global:
- StateStorage1D (SoA layout)
- accessed as: U(k, i)

Local:
- Quantity (single coupled state)
- InterfaceWorkspace1D (collections of Quantity)

---

## 3. Measurement Goal

Measure:

total cost of method stack = method + abstraction overhead

Includes:
- reconstruction
- flux computation
- transforms
- integrator

---

## 4. Comparison Unit

A method = full stack:

Examples:
- MUSCL + Primitive + Rusanov + SSPRK2
- PPM + HLLC + SSPRK3
- WENO + Characteristic + LF + SSPRK3

---

## 5. Data Layout Policy

Global (SoA):
U(k, i)

Local (AoS via Quantity):
Quantity q:
    q[k]

Stencil:
    Quantity stencil[s]

Interface states:
    UL, UR : Quantity

Flux:
    F : Quantity

---

## 6. Execution Model

1. Apply BC
2. Compute RHS:
   - loop interfaces
   - gather stencil into Quantity objects
   - apply transform (optional)
   - reconstruct UL/UR (Quantity)
   - compute flux (Quantity)
   - accumulate RHS
3. Time integration

---

## 7. Extensibility

Initial:
- 1D
- hyperbolic systems
- explicit time integration

Later:
- WENO, PPM variants
- characteristic reconstruction
- 2D extension

---

## 8. Constraints

- no global interface storage
- reusable workspace
- interchangeable components
- fixed global data layout (SoA)
- local operations must use Quantity (AoS)

---

## 9. Usage

- controlled experiments
- compare methods
- measure:
  - error norms
  - convergence
  - runtime

---

## 10. Minimal Target

Linear Advection
+ Piecewise Constant
+ Upwind
+ Forward Euler

Extend to:
- MUSCL
- Rusanov
- SSPRK
- Euler
- higher-order methods

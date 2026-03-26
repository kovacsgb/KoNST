# CFD Framework Implementation Tasks (v2)

## 0. Global Architecture
Pipeline:
StateStorage1D U → InterfaceFluxKernel1D → SpatialOperator1D → TimeIntegrator1D → U

Rules:
- Global data: SoA layout
- Local ops: `Quantity` objects (AoS per state)
- No stored interface states

---

## 1. Geometry
Classes:
- Grid1D (abstract)
- UniformGrid1D

Tasks:
- Implement uniform grid indexing
- Handle ghost cells

---

## 2. State Storage
Class:
- StateStorage1D

Tasks:
- Implement SoA layout: data_[k * N + i]
- Implement resize, access, fill, zero
- Provide access for `Quantity::fetchFrom(...)`
- Provide access for `Quantity::scatterTo(...)`

---

## 3. Quantity
Class:
- Quantity

Tasks:
- Implement local coupled state storage: values_[k]
- Implement resize(nvar)
- Implement operator[](k)
- Implement data() access
- Implement zero()
- Implement fetchFrom(StateStorage1D, i)
- Implement scatterTo(StateStorage1D, i)

---

## 4. Equation System
Classes:
- EquationSystem1D
- LinearAdvection1D / Euler1D

Tasks:
- Update interfaces to use `Quantity` instead of raw arrays
- Implement scalar advection
- Extend to Euler equations

---

## 5. Boundary Conditions
Classes:
- BoundaryCondition1D
- PeriodicBC1D / OutflowBC1D

Tasks:
- Implement ghost cell filling

---

## 6. Reconstruction
Classes:
- Reconstruction1D
- PiecewiseConstant / MUSCL

Tasks:
- Update interface:
  - input: `const Quantity* stencil`
  - output: `Quantity& UL, Quantity& UR`
- Implement constant reconstruction
- Extend to MUSCL

---

## 7. Transform
Classes:
- ReconstructionTransform1D
- Identity / Primitive

Tasks:
- Update interfaces:
  - input/output: `Quantity`
- Implement identity transform
- Add primitive transform

---

## 8. Numerical Flux
Classes:
- NumericalFlux1D
- Upwind / Rusanov

Tasks:
- Update interface:
  - input: `const Quantity& UL, const Quantity& UR`
  - output: `Quantity& F`
- Implement upwind flux
- Implement Rusanov flux

---

## 9. Workspace
Class:
- InterfaceWorkspace1D

Tasks:
- Allocate once
- Store stencil as `std::vector<Quantity>`
- Store transformed stencil as `std::vector<Quantity>`
- Store:
  - UL : Quantity
  - UR : Quantity
  - Flux : Quantity
  - UCell : Quantity
  - WCell : Quantity
- Provide:
  - stencil access: `stencil[s]`
  - transformed stencil access
  - UL(), UR(), Flux() accessors

---

## 10. Interface Kernel
Class:
- InterfaceFluxKernel1D

Tasks:
- Gather stencil into `Quantity`:
  - stencil[s].fetchFrom(U, i_s)
- Apply transform:
  - stencil → transformed stencil
- Reconstruct:
  - stencil → UL, UR
- Apply inverse transform (if needed)
- Compute flux:
  - computeFlux(UL, UR, F)
- Use `Quantity` for all local operations

---

## 11. Spatial Operator
Classes:
- SpatialOperator1D
- GodunovStreamingOperator1D

Tasks:
- Loop interfaces
- Call interface kernel
- Accumulate flux to RHS

---

## 12. Time Integration
Classes:
- TimeIntegrator1D
- ForwardEuler / SSPRK2

Tasks:
- Implement Euler
- Extend to RK2

---

## 13. Simulation Driver
Class:
- Simulation1D

Tasks:
- Time loop
- CFL timestep
- Apply BC
- Call integrator

---

## 14. Implementation Order
1. Grid + Storage
2. Quantity
3. Linear Advection
4. Boundary Conditions
5. Constant Reconstruction + Upwind
6. Workspace
7. Interface Kernel
8. Spatial Operator
9. Euler Integrator
10. Simulation Driver
11. MUSCL + Rusanov
12. SSPRK2
13. Euler + Primitive Transform

---

## 15. Data Flow
U → stencil (Quantity[]) → UL/UR (Quantity) → Flux (Quantity) → RHS → Time step → U

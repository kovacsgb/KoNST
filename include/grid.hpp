#pragma once
#include <cstdarg>
#include <vector>

class Grid1D
{
protected:
    int nvars;
    
public:
    Grid1D(int nvar) : nvars(nvar) {}
    virtual ~Grid1D();
    virtual void set_element(double value, int indices...) = 0;
    virtual double get_element(int indices...) const = 0;
    virtual void update(Grid1D& new_grid)=0;
    virtual size_t getN() const =0;
    virtual double getDx() const = 0;
    virtual double getX0() const = 0;
    virtual double getX(int i) const = 0;
};



class UniformGrid1D : public Grid1D
{
    private:
        int N;
        int N_ghost;
        double dx;
        double x0;
        std::vector<double> mesh;
    public:
        UniformGrid1D(int N, int N_ghost, int nvar, double dx, double x0) : Grid1D(nvar), N(N), N_ghost(N_ghost), dx(dx), x0(x0),
        mesh(std::vector<double>(N + 2 * N_ghost, 0.0))
        {
        }
        void set_element(double value, int indices...) override;
        double get_element(int indices...) const override;
        void update(Grid1D& new_grid) override;
        size_t getN() const override;
        double getDx() const override;
        double getX0() const override;
        double getX(int i) const override;
};
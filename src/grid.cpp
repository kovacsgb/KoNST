#include "grid.hpp"



Grid1D::~Grid1D(){}


void UniformGrid1D::set_element(double value, int indices...)
{
    va_list args;
    va_start(args, indices);
    int i = indices;
    mesh[i + N_ghost] = value;
    va_end(args);
}

double UniformGrid1D::get_element(int indices...) const
{
    va_list args;
    va_start(args, indices);
    int i = indices;
    double value = mesh[i + N_ghost];
    va_end(args);
    return value;
}

void UniformGrid1D::update(Grid1D& new_grid)
{
    UniformGrid1D& new_grid_1d = static_cast<UniformGrid1D&>(new_grid);
    this->mesh = new_grid_1d.mesh;
}

size_t UniformGrid1D::getN() const { return N; }

double UniformGrid1D::getDx() const { return dx; }

double UniformGrid1D::getX0() const { return x0; }

double UniformGrid1D::getX(int i) const { return x0 + (i - N_ghost) * dx; }
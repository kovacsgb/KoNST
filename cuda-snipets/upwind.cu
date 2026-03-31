#include <vector>
#include <iostream>
#include <cuda_runtime_api.h>
#include <algorithm>
#include <chrono>
/**
 * Basic upwind example
 * ---------------------
 * 
 * What do we need here:
 *  - A Grid to store the data.
 *  - FT time integrator
 *  - Constant reconsturiction with uwind differencing. i.e. Flux-generator
 *  - class describing the equation system
 * 
 */

struct Grid
{
    std::vector<double> x;
    std::vector<double> var;

    void Update(Grid& g)
    {
        std::copy(x.begin(), x.end(), g.x.begin());
        std::copy(var.begin(), var.end(), g.var.begin());
        
    }
};

__host__ __device__ struct Equation
{
    double vel;
    __host__ __device__ double Flux ( double q)
    {
        return vel*q;
    }
};
__device__ double Upwind_Flux(double var_minus, double var_plus, Equation* Eq)
{
    if(Eq->vel  > 0)
    {
        return Eq->Flux(var_minus);
    }
    else
    {
        return Eq->Flux(var_plus);
    }
}

__global__ void FT_Step(double* g, double* g_new, int length,double dt,double dx,  Equation* eq)
{
        int i = blockIdx.x * blockDim.x + threadIdx.x;
        //i++;
        if(i==0 || i>=length-1) return;
        double var_minus = g[i-1];
        double var_plus = g[i+1];
        double var_center = g[i];
        g_new[i] = g[i] - dt/dx*(Upwind_Flux(var_center, var_plus, eq) - Upwind_Flux(var_minus, var_center, eq));
    
}

__global__ void Boundary_Conditions(double* g, int length)
{
    g[0] = g[length-2];
    g[length-1] = g[1];
}




int main()
{
    Equation eq{4.0};
    Grid q;
    int vecLength = 1024<<10;
    q.x = std::vector<double>(vecLength,0.0);
    q.var = std::vector<double>(vecLength,0.0);
    double x0,x1;
    x0=-1000;
    x1=1000;
    std::generate(q.x.begin(), q.x.end(), [n=0,x0,x1,vecLength]() mutable {
         return x0 + n++*(x1-x0)/static_cast<double>(vecLength); });

    std::transform(q.x.begin(), q.x.end(), q.var.begin(), [eq](double x) {
        return (x>-2.5 && x<2.5) ? 2.0 : 1.0;
    });

    Grid q_new;
    q_new.x = std::vector<double>(vecLength,0.0);
    q_new.var = std::vector<double>(vecLength,0.0);

    q.Update(q_new);

    double* q1_x, *q1_var, *q2_x, *q2_var;
    size_t totalSize = q.x.size() * sizeof(double);
    Equation* eq_ptr = &eq;
    Equation* eq_dev_ptr;
    cudaMallocHost(&eq_dev_ptr, sizeof(Equation));
    cudaMemcpy(eq_dev_ptr, &eq, sizeof(Equation), cudaMemcpyHostToDevice);
    cudaMallocHost(&q1_x,totalSize);
    cudaMallocHost(&q1_var,totalSize);
    cudaMallocHost(&q2_x,totalSize);
    cudaMallocHost(&q2_var,totalSize);

    cudaMemcpy(q1_x,q.x.data(),totalSize,cudaMemcpyHostToDevice);
    cudaMemcpy(q1_var,q.var.data(),totalSize,cudaMemcpyHostToDevice);
    cudaMemcpy(q2_x,q_new.x.data(),totalSize,cudaMemcpyHostToDevice);
    cudaMemcpy(q2_var,q_new.var.data(),totalSize,cudaMemcpyHostToDevice);  

    double t0=0;
    double t1=10;
    double dt = 0.9*std::abs((q.x[1]-q.x[0])/eq.vel);
    std::cerr << "Time step: " << dt << std::endl;
    int threads = 512;
    int blocks = (vecLength + threads - 1) / threads;
    auto start = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed{0};
    std::chrono::duration<double> elapsed_bc{0};
    size_t counter=0;
    for(double t=t0; t<t1; t+=dt)
    {
        auto step_start = std::chrono::high_resolution_clock::now();
        FT_Step<<<blocks,threads>>>(q1_var,q2_var,vecLength,dt,q.x[1]-q.x[0],eq_dev_ptr);
        cudaDeviceSynchronize();
        auto step_end = std::chrono::high_resolution_clock::now();
        elapsed += step_end - step_start;
        step_start = std::chrono::high_resolution_clock::now();
        Boundary_Conditions<<<1,1>>>(q2_var,vecLength);
        cudaDeviceSynchronize();
        step_end = std::chrono::high_resolution_clock::now();
        elapsed_bc += step_end - step_start;

        std::swap(q1_var,q2_var);
        std::cerr << "Time: " << t << std::endl;
        counter++;
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed_total = end - start;
    std::cerr << "Total elapsed time: " << elapsed_total.count()*1e6 << " microseconds" << std::endl;
    std::cerr << "Number of time steps: " << counter << std::endl;
    std::cerr << "Average time per step: " << elapsed.count()/static_cast<double>(counter)*1e6 << " microseconds" << std::endl;
    std::cerr << "Average time for BCs: " << elapsed_bc.count()/static_cast<double>(counter)*1e6 << " microseconds" << std::endl;
    //cudaMemcpy(q.var.data(),q1_var,totalSize,cudaMemcpyDeviceToHost);
    cudaMemcpy(q_new.var.data(),q2_var,totalSize,cudaMemcpyDeviceToHost);

    for(int i=0; i<vecLength; i++)
    {
        std::cout << q_new.x[i] << " " << q_new.var[i] << std::endl;
    }
    return 0;
}




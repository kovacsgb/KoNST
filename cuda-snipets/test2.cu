/**
 * Upwind scheme CUDA snippets for experimenting.
 */

#include <cuda_runtime_api.h>
#include <memory.h>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <stdio.h>
#include <cuda/std/cmath>

__global__ void vecAdd(double* A, double* B, double* C, int vectorLength)
{
    int workIndex = threadIdx.x + blockIdx.x*blockDim.x;
    if(workIndex < vectorLength)
    {
        C[workIndex] = A[workIndex] + B[workIndex];
    }
}

void initArray(double* A, int length)
{
     std::srand(std::time({}));
    for(int i=0; i<length; i++)
    {
        A[i] = rand() / (double)RAND_MAX;
    }
}

void serialVecAdd(double* A, double* B, double* C,  int length)
{
    for(int i=0; i<length; i++)
    {
        C[i] = A[i] + B[i];
    }
}

bool vectorApproximatelyEqual(double* A, double* B, int length, double epsilon=0.00001)
{
    for(int i=0; i<length; i++)
    {
        if(fabs(A[i] -B[i]) > epsilon)
        {
            printf("Index %d mismatch: %f != %f", i, A[i], B[i]);
            return false;
        }
    }
    return true;
}

//explicit-memory-begin
void explicitMemExample(int vectorLength)
{
    // Pointers for host memory
    double* A = nullptr;
    double* B = nullptr;
    double* C = nullptr;
    double* comparisonResult = (double*)malloc(vectorLength*sizeof(double));
    
    // Pointers for device memory
    double* devA = nullptr;
    double* devB = nullptr;
    double* devC = nullptr;

    //Allocate Host Memory using cudaMallocHost API. This is best practice
    // when buffers will be used for copies between CPU and GPU memory
    cudaMallocHost(&A, vectorLength*sizeof(double));
    cudaMallocHost(&B, vectorLength*sizeof(double));
    cudaMallocHost(&C, vectorLength*sizeof(double));

    // Initialize vectors on the host
    initArray(A, vectorLength);
    initArray(B, vectorLength);

    // start-allocate-and-copy
    // Allocate memory on the GPU
    cudaMalloc(&devA, vectorLength*sizeof(double));
    cudaMalloc(&devB, vectorLength*sizeof(double));
    cudaMalloc(&devC, vectorLength*sizeof(double));

    // Copy data to the GPU
    cudaMemcpy(devA, A, vectorLength*sizeof(double), cudaMemcpyDefault);
    cudaMemcpy(devB, B, vectorLength*sizeof(double), cudaMemcpyDefault);
    cudaMemset(devC, 0, vectorLength*sizeof(double));
    // end-allocate-and-copy

    // Launch the kernel
    int threads = 1024;
    int blocks = (vectorLength + threads - 1) / threads;
    printf("Launching kernel with %d blocks and %d threads\n", blocks, threads);
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    vecAdd<<<blocks, threads>>>(devA, devB, devC, vectorLength);
    // wait for kernel execution to complete
    cudaDeviceSynchronize();
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed_seconds = end - start;
    printf("Kernel execution took %f microseconds\n", elapsed_seconds.count()*1e6);//us

    // Copy results back to host
    cudaMemcpy(C, devC, vectorLength*sizeof(double), cudaMemcpyDefault);

    // Perform computation serially on CPU for comparison
    std::chrono::steady_clock::time_point cpuStart = std::chrono::steady_clock::now();
    serialVecAdd(A, B, comparisonResult, vectorLength);
    std::chrono::steady_clock::time_point cpuEnd = std::chrono::steady_clock::now();
    std::chrono::duration<double> cpu_elapsed_seconds = cpuEnd - cpuStart;
    printf("CPU execution took %f microseconds\n", cpu_elapsed_seconds.count()*1e6);//us 

    // Confirm that CPU and GPU got the same answer
    if(vectorApproximatelyEqual(C, comparisonResult, vectorLength))
    {
        printf("Explicit Memory: CPU and GPU answers match\n");
    }
    else
    {
        printf("Explicit Memory: Error - CPU and GPU answers to not match\n");
    }

    // clean up
    cudaFree(devA);
    cudaFree(devB);
    cudaFree(devC);
    cudaFreeHost(A);
    cudaFreeHost(B);
    cudaFreeHost(C);
    free(comparisonResult);
}
//explicit-memory-end


int main(int argc, char** argv)
{
    int vectorLength = 1<<20;
    if(argc >=2)
    {
        vectorLength = std::atoi(argv[1]);

    }
    printf("Using vector length %d\n", vectorLength);
    explicitMemExample(vectorLength);		
    return 0;
}
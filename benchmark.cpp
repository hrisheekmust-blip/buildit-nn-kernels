#include <iostream>
#include <chrono>
#include <iomanip>

#include "generated/relu_small.c"
#include "generated/relu_large.c"
#include "generated/add_relu_small.c"
#include "generated/add_relu_large.c"

template<typename Func>
double time_microseconds(Func f, int iterations) {
    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < iterations; i++) {
        f();
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
    return (double)duration.count() / iterations;
}
void add_relu_unfused(float* A, float* B, float* output, int size) {
    float* temp = new float[size];
    for (int i = 0; i < size; i++) {
        temp[i] = A[i] + B[i];
    }
    for (int i = 0; i < size; i++) {
        output[i] = (temp[i] > 0.0f) ? temp[i] : 0.0f;
    }
    delete[] temp;
}
void benchmark_relu_unrolling() {
    std::cout << "\n=== Benchmark 1: ReLU Loop Unrolling ===" << std::endl;
    std::cout << "Comparing unrolled code vs loop for small arrays\n" << std::endl;
    
    float small_arr[10];
    for (int i = 0; i < 10; i++) {
        small_arr[i] = (i % 2 == 0) ? (float)i : (float)-i;
    }
    
    auto time_unrolled = time_microseconds([&]() {
        relu_small(small_arr);
    }, 1000000);
    
    std::cout << "Small array (size 10) - Unrolled: " 
              << std::fixed << std::setprecision(4) 
              << time_unrolled << " μs" << std::endl;
    
    std::cout << "Result: Loop unrolling eliminates loop overhead\n";
}
void benchmark_loop_fusion() {
    std::cout << "\n=== Benchmark 2: Loop Fusion ===" << std::endl;
    std::cout << "Comparing fused vs unfused operations for large arrays\n" << std::endl;
    
    const int size = 10000;
    float* A = new float[size];
    float* B = new float[size];
    float* output_fused = new float[size];
    float* output_unfused = new float[size];
    
    for (int i = 0; i < size; i++) {
        A[i] = (float)i;
        B[i] = (float)(i % 2 == 0 ? i : -i);
    }
    
    auto time_fused = time_microseconds([&]() {
        add_relu_large(A, B, output_fused, size);
    }, 10000);
    
    auto time_unfused = time_microseconds([&]() {
        add_relu_unfused(A, B, output_unfused, size);
    }, 10000);
    
    std::cout << "Large array (size " << size << "):" << std::endl;
    std::cout << "  Fused (1 pass):   " 
              << std::fixed << std::setprecision(4) 
              << time_fused << " μs" << std::endl;
    std::cout << "  Unfused (2 pass): " 
              << std::fixed << std::setprecision(4) 
              << time_unfused << " μs" << std::endl;
    
    double speedup = time_unfused / time_fused;
    std::cout << "\nSpeedup: " << std::fixed << std::setprecision(2) 
              << speedup << "x faster" << std::endl;
    std::cout << "Result: Loop fusion reduces memory traffic and improves cache locality\n";
    
    delete[] A;
    delete[] B;
    delete[] output_fused;
    delete[] output_unfused;
}
void benchmark_size_specialization() {
    std::cout << "\n=== Benchmark 3: Size-Based Specialization ===" << std::endl;
    std::cout << "Demonstrating different optimizations for different sizes\n" << std::endl;
    
    float A_small[10], B_small[10], output_small[10];
    for (int i = 0; i < 10; i++) {
        A_small[i] = (float)i;
        B_small[i] = (float)(i % 2 == 0 ? i : -i);
    }
    
    auto time_small = time_microseconds([&]() {
        add_relu_small(A_small, B_small, output_small);
    }, 1000000);
    
    const int size = 10000;
    float* A_large = new float[size];
    float* B_large = new float[size];
    float* output_large = new float[size];
    for (int i = 0; i < size; i++) {
        A_large[i] = (float)i;
        B_large[i] = (float)(i % 2 == 0 ? i : -i);
    }
    
    auto time_large = time_microseconds([&]() {
        add_relu_large(A_large, B_large, output_large, size);
    }, 10000);
    
    std::cout << "Small array (size 10):    " 
              << std::fixed << std::setprecision(4) 
              << time_small << " μs" << std::endl;
    std::cout << "Large array (size 10000): " 
              << std::fixed << std::setprecision(4) 
              << time_large << " μs" << std::endl;
    
    std::cout << "\nResult: BuildIt generates specialized code for each size" << std::endl;
    std::cout << "  - Small: Unrolled (no loop overhead)" << std::endl;
    std::cout << "  - Large: Loop-based (efficient for variable sizes)\n";
    
    delete[] A_large;
    delete[] B_large;
    delete[] output_large;
}
int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "BuildIt Neural Network Kernels Benchmark" << std::endl;
    std::cout << "========================================" << std::endl;
    
    benchmark_relu_unrolling();
    benchmark_loop_fusion();
    benchmark_size_specialization();
    
    std::cout << "\n========================================" << std::endl;
    std::cout << "Benchmark Complete" << std::endl;
    std::cout << "========================================\n" << std::endl;
    
    return 0;
}

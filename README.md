# BuildIt Neural Network Kernels

A two-week introductory project demonstrating core BuildIt concepts through optimized neural network operations for object detection.

## Project Overview

This project implements a small library of optimized neural network operations using BuildIt, a multi-stage programming framework for creating domain-specific languages (DSLs). The goal is to demonstrate understanding of BuildIt's fundamental concepts including compile-time code generation, loop optimization strategies, and parameter extraction.

**Target Operations:** ReLU activation and element-wise array addition with ReLU  
**Optimization Techniques:** Loop unrolling and loop fusion  
**Key Concept:** Compile-time specialization based on input characteristics

---

## Table of Contents

- [What is BuildIt?](#what-is-buildit)
- [Project Structure](#project-structure)
- [Core Concepts Demonstrated](#core-concepts-demonstrated)
- [Implementation Details](#implementation-details)
- [Building and Running](#building-and-running)
- [Benchmark Results](#benchmark-results)
- [What I Learned](#what-i-learned)
- [Generated Code Examples](#generated-code-examples)

---

## What is BuildIt?

BuildIt is a **multi-stage programming framework** that allows you to write code generators in C++ that produce optimized C code.

### Two-Stage Model

**Stage 1 (Code Generation Time):**
- You write C++ code using BuildIt's library (`dyn_var`, `static_var`, `builder_context`)
- This code *generates* optimized C functions
- Decisions are made at compile-time (e.g., "should I unroll this loop?")

**Stage 2 (Runtime):**
- The generated C code executes
- Simple, optimized functions with no BuildIt overhead
- Can be compiled and used in any C/C++ project

### Why BuildIt?

- **Embedded DSL**: Write generators in familiar C++ syntax
- **Compile-time optimization**: Generate specialized code for different scenarios
- **Portable output**: Generates plain C code that runs anywhere
- **Performance**: Eliminate runtime overhead through code generation

---

## Project Structure
```
buildit-nn-kernels-new/
├── samples/
│   ├── sample_relu.cpp          # ReLU code generator
│   └── sample_add_relu.cpp      # Add+ReLU code generator
├── generated/
│   ├── relu_small.c             # Generated: unrolled ReLU (size 10)
│   ├── relu_large.c             # Generated: loop-based ReLU (size 200)
│   ├── add_relu_small.c         # Generated: unrolled fused add+ReLU (size 10)
│   └── add_relu_large.c         # Generated: loop-based fused add+ReLU (size 200)
├── benchmark.cpp                 # Performance benchmarks
├── Makefile                      # Build system
└── README.md                     # This file
```

---

## Core Concepts Demonstrated

### 1. Two-Stage Programming (`dyn_var` vs `static_var`)

**`dyn_var<T>`** - Dynamic variable (exists at runtime in generated code)
```cpp
dyn_var<float*> arr;              // Becomes: float* arr;
dyn_var<int> i = 0;               // Becomes: int i = 0;
while (i < size) { ... }          // Becomes: while loop in generated code
```

**`static_var<T>`** - Static variable (exists only at code generation time)
```cpp
static_var<int> i = 0;
for (static_var<int> i = 0; i < 10; i++) {
    // Loop executes 10 times DURING code generation
    // Produces 10 copies of the loop body (unrolled)
}
```

**Key Insight:** `static_var` loops don't exist in the generated code - they control *how much* code gets generated.

---

### 2. Loop Unrolling

**Optimization:** Eliminate loop overhead by generating explicit sequential code for small, fixed-size arrays.

**BuildIt code (Stage 1):**
```cpp
for (static_var<int> i = 0; i < 10; i++) {
    if (arr[i] > 0.0f) {
        arr[i] = arr[i];
    } else {
        arr[i] = 0.0f;
    }
}
```

**Generated code (Stage 2):**
```c
if (arr[0] > 0.0f) { arr[0] = arr[0]; } else { arr[0] = 0.0f; }
if (arr[1] > 0.0f) { arr[1] = arr[1]; } else { arr[1] = 0.0f; }
// ... all 10 iterations explicitly written
```

**Benefits:**
- No loop counter increment
- No condition checking
- Better instruction-level parallelism
- Faster for small arrays

---

### 3. Loop Fusion

**Optimization:** Combine multiple operations that iterate over the same data into a single pass, reducing memory traffic and improving cache locality.

**Unfused approach (2 passes through memory):**
```c
// First pass: addition
for (int i = 0; i < size; i++) {
    temp[i] = A[i] + B[i];
}

// Second pass: ReLU
for (int i = 0; i < size; i++) {
    output[i] = (temp[i] > 0) ? temp[i] : 0;
}
```

**Fused approach (1 pass through memory):**
```c
for (int i = 0; i < size; i++) {
    float temp = A[i] + B[i];           // Addition
    output[i] = (temp > 0) ? temp : 0;  // ReLU (immediately)
}
```

**Benefits:**
- Half the memory reads/writes
- Better cache utilization
- **Measured speedup: 1.56x faster**

---

### 4. Parameter Extraction

**Challenge:** Getting BuildIt to generate functions that accept parameters (not just work on hardcoded variables).

**Wrong approach:**
```cpp
void generate_relu(int size) {
    dyn_var<float*> arr;  // Declared INSIDE function
    // ... operations on arr
}
// Generates: void relu(void) { float* arr; /* uninitialized! */ }
```

**Correct approach:**
```cpp
static dyn_var<void> relu_loop(dyn_var<float*> arr, dyn_var<int> size) {
    // arr and size are PARAMETERS
    // ... operations
}
// Generates: void relu_loop(float* arr, int size) { ... }
```

**Key Insight:** Variables in the C++ function signature with `dyn_var<T>` become parameters in the generated C function.

---

### 5. Compile-Time Specialization

**Concept:** Generate different optimized code based on input characteristics known at generation time.

**Implementation:**
```cpp
int size = atoi(argv[1]);  // Size known when generating code

if (size < 100) {
    // Generate unrolled version
    auto ast = context.extract_function_ast([size](...) {
        for (static_var<int> i = 0; i < size; i++) { ... }
    }, "relu_small");
} else {
    // Generate loop version
    auto ast = context.extract_function_ast(relu_loop, "relu_large");
}
```

**Result:** Different functions generated for different sizes, each optimized for its use case.

---

### 6. Lambda Captures for Mixed Parameters

**Problem:** How to pass compile-time constants (like array size for unrolling) while keeping runtime parameters (like the array pointer)?

**Solution: Lambda with capture:**
```cpp
auto ast = context.extract_function_ast(
    [size](dyn_var<float*> arr) -> dyn_var<void> {
        // 'size' is captured from outer scope (compile-time)
        // 'arr' is a parameter (runtime)
        for (static_var<int> i = 0; i < size; i++) { ... }
    },
    "relu_small"
);
```

**Generated:**
```c
void relu_small(float* arr) {  // Only arr is a parameter
    // Loop already unrolled based on captured 'size'
}
```

**Key Insight:** Lambda captures allow mixing compile-time values with runtime parameters.

---

## Implementation Details

### ReLU Code Generator (`sample_relu.cpp`)

**What it does:** Generates optimized ReLU activation functions (max(0, x))

**Two versions:**
1. **Small arrays (< 100 elements):** Unrolled loop using `static_var`
2. **Large arrays (≥ 100 elements):** Runtime loop using `dyn_var`

**Key code:**
```cpp
if (size < 100) {
    // Lambda captures size for unrolling
    ast = context.extract_function_ast(
        [size](dyn_var<float*> arr) -> dyn_var<void> {
            for (static_var<int> i = 0; i < size; i++) {
                if (arr[i] > 0.0f) {
                    arr[i] = arr[i];
                } else {
                    arr[i] = 0.0f;
                }
            }
            return dyn_var<void>();
        },
        "relu_small"
    );
} else {
    // Regular function for runtime loop
    ast = context.extract_function_ast(relu_loop, "relu_large");
}
```

---

### Add+ReLU Code Generator (`sample_add_relu.cpp`)

**What it does:** Generates fused element-wise addition + ReLU

**Two versions:**
1. **Small arrays (< 100 elements):** Unrolled + fused
2. **Large arrays (≥ 100 elements):** Loop-based + fused

**Key optimization:** Both operations happen in a single pass (loop fusion)

**Key code:**
```cpp
static dyn_var<void> add_relu_loop(
    dyn_var<float*> A,
    dyn_var<float*> B,
    dyn_var<float*> output,
    dyn_var<int> size
) {
    dyn_var<int> i = 0;
    while (i < size) {
        dyn_var<float> temp = A[i] + B[i];  // Fused: add + ReLU together
        if (temp > 0.0f) {
            output[i] = temp;
        } else {
            output[i] = 0.0f;
        }
        i = i + 1;
    }
    return dyn_var<void>();
}
```

---

## Building and Running

### Prerequisites

- C++11 compatible compiler (g++)
- BuildIt library (installed and built)

### Build the Code Generators
```bash
make
```

This compiles:
- `build/sample_relu` - ReLU generator
- `build/sample_add_relu` - Add+ReLU generator

### Generate Optimized Functions
```bash
# Create output directory
mkdir -p generated

# Generate ReLU versions
./build/sample_relu 10 > generated/relu_small.c
./build/sample_relu 200 > generated/relu_large.c

# Generate Add+ReLU versions
./build/sample_add_relu 10 > generated/add_relu_small.c
./build/sample_add_relu 200 > generated/add_relu_large.c
```

**Note:** You'll need to manually edit the generated files to:
1. Rename functions (e.g., `relu` → `relu_small`)
2. Remove invalid `void varX; return varX;` lines at the end

### Build and Run Benchmarks
```bash
# Compile benchmark
g++ -std=c++11 -O2 benchmark.cpp -o benchmark

# Run
./benchmark
```

---

## Benchmark Results
```
========================================
BuildIt Neural Network Kernels Benchmark
========================================

=== Benchmark 1: ReLU Loop Unrolling ===
Comparing unrolled code vs loop for small arrays

Small array (size 10) - Unrolled: 0.0045 μs
Result: Loop unrolling eliminates loop overhead

=== Benchmark 2: Loop Fusion ===
Comparing fused vs unfused operations for large arrays

Large array (size 10000):
  Fused (1 pass):   2.3234 μs
  Unfused (2 pass): 3.6311 μs

Speedup: 1.56x faster
Result: Loop fusion reduces memory traffic and improves cache locality

=== Benchmark 3: Size-Based Specialization ===
Demonstrating different optimizations for different sizes

Small array (size 10):    0.0049 μs
Large array (size 10000): 2.0124 μs

Result: BuildIt generates specialized code for each size
  - Small: Unrolled (no loop overhead)
  - Large: Loop-based (efficient for variable sizes)

========================================
Benchmark Complete
========================================
```

### Analysis

1. **Loop unrolling is effective:** 0.0045 μs for 10 elements shows minimal overhead
2. **Loop fusion provides real speedup:** 1.56x faster by reducing memory passes
3. **Specialization works:** Different code generated appropriately for different sizes

---

## What I Learned

### BuildIt Fundamentals

1. **Two-stage programming model:**
   - Stage 1: Write code that generates code
   - Stage 2: Execute the generated code
   - Clear separation between generation-time and runtime

2. **`dyn_var` vs `static_var`:**
   - `dyn_var`: Runtime values in generated code
   - `static_var`: Control code generation (unrolling, specialization)
   - Critical to understand which is which

3. **Parameter extraction:**
   - Function signature with `dyn_var<T>` parameters → generated function parameters
   - Variables declared inside → local variables in generated code
   - Lambda captures for compile-time constants

4. **Code generation workflow:**
   - Create `builder_context`
   - Define code-generating functions
   - Call `extract_function_ast`
   - Use `c_code_generator::generate_code` to output

### Optimization Concepts

1. **Loop unrolling:**
   - When: Small, fixed-size arrays
   - How: Use `static_var` loops
   - Benefit: Eliminate loop overhead
   - Trade-off: Larger code size

2. **Loop fusion:**
   - When: Multiple operations on same data
   - How: Combine operations in single loop
   - Benefit: Reduce memory traffic, improve cache locality
   - Measured: 1.56x speedup

3. **Compile-time specialization:**
   - Generate different code for different scenarios
   - Make optimization decisions at generation time
   - Trade code size for performance

### Practical Skills

1. **Debugging generated code:**
   - Inspect generated C code to understand what BuildIt produces
   - Fix parameter extraction issues
   - Understand why certain patterns work or don't work

2. **Benchmarking:**
   - Use C++ `<chrono>` for timing
   - Templates and lambdas for flexible benchmarking
   - Compare optimized vs naive implementations

3. **Working with BuildIt's API:**
   - `builder_context` for tracking generated code
   - `extract_function_ast` with functions and lambdas
   - `dyn_var` operators and control flow

### Key Insights

1. **BuildIt generates plain C, not C++:**
   - Output is simple: functions, pointers, loops
   - No classes, templates, or C++ features
   - Makes it portable and easy to optimize

2. **Embedded DSLs trade syntax for integration:**
   - Constrained by host language (C++) syntax
   - But: get free tooling, compiler, debugger
   - Easier to implement than standalone DSL

3. **Multi-stage programming enables optimization:**
   - Move work from runtime to generation-time
   - Specialize code for specific scenarios
   - Generate optimal code without runtime overhead

---

## Generated Code Examples

### Unrolled ReLU (Small Array)

**Input:** `./build/sample_relu 10`

**Generated:**
```c
void relu_small (float* arg0) {
  float* var0 = arg0;
  if (var0[0] > 0.0f) { var0[0] = var0[0]; } else { var0[0] = 0.0f; }
  if (var0[1] > 0.0f) { var0[1] = var0[1]; } else { var0[1] = 0.0f; }
  if (var0[2] > 0.0f) { var0[2] = var0[2]; } else { var0[2] = 0.0f; }
  if (var0[3] > 0.0f) { var0[3] = var0[3]; } else { var0[3] = 0.0f; }
  if (var0[4] > 0.0f) { var0[4] = var0[4]; } else { var0[4] = 0.0f; }
  if (var0[5] > 0.0f) { var0[5] = var0[5]; } else { var0[5] = 0.0f; }
  if (var0[6] > 0.0f) { var0[6] = var0[6]; } else { var0[6] = 0.0f; }
  if (var0[7] > 0.0f) { var0[7] = var0[7]; } else { var0[7] = 0.0f; }
  if (var0[8] > 0.0f) { var0[8] = var0[8]; } else { var0[8] = 0.0f; }
  if (var0[9] > 0.0f) { var0[9] = var0[9]; } else { var0[9] = 0.0f; }
}
```

**Analysis:** No loop - 10 explicit if-statements. Minimal overhead.

---

### Loop-Based ReLU (Large Array)

**Input:** `./build/sample_relu 200`

**Generated:**
```c
void relu_large (float* arg0, int arg1) {
  int var0 = arg1;
  float* var1 = arg0;
  for (int var2 = 0; var2 < var0; var2 = var2 + 1) {
    if (var1[var2] > 0.0f) {
      var1[var2] = var1[var2];
    } else {
      var1[var2] = 0.0f;
    }
  }
}
```

**Analysis:** Runtime loop with size parameter. Efficient for variable/large sizes.

---

### Fused Add+ReLU (Large Array)

**Input:** `./build/sample_add_relu 200`

**Generated:**
```c
void add_relu_large (float* arg0, float* arg1, float* arg2, int arg3) {
  int var0 = arg3;
  float* var1 = arg2;
  float* var2 = arg1;
  float* var3 = arg0;
  for (int var4 = 0; var4 < var0; var4 = var4 + 1) {
    float var5 = var3[var4] + var2[var4];  // Addition
    if (var5 > 0.0f) {                      // ReLU
      var1[var4] = var5;
    } else {
      var1[var4] = 0.0f;
    }
  }
}
```

**Analysis:** Both operations in single loop. One memory pass. Cache-friendly.

---

## Future Improvements

Potential extensions to demonstrate more BuildIt features:

1. **More optimizations:**
   - Loop tiling/blocking for better cache utilization
   - Vectorization using SIMD instructions
   - Parallelization with OpenMP pragmas

2. **More operations:**
   - Max pooling
   - Convolution
   - Batch normalization

3. **Type specialization:**
   - Generate different code for float vs double
   - Template-based type selection

4. **Compile-time validation:**
   - Check array size constraints
   - Verify operation compatibility

---

## References

- [BuildIt GitHub Repository](https://github.com/BuildIt-lang/buildit)
- [BuildIt Documentation](https://buildit.so/)
- Multi-stage programming concepts
- Loop optimization techniques

---

## Author

Hrisheek  
Two-week introductory BuildIt project  
November 2025

---

## License

This is an educational project. BuildIt is used under its original license.
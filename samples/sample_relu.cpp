#include "blocks/c_code_generator.h"
#include "builder/builder.h"
#include "builder/builder_context.h"
#include "builder/dyn_var.h"
#include "builder/static_var.h"
#include <iostream>
#include <cstdlib>

using builder::dyn_var;
using builder::static_var;

// =============================================================================
// LOOP VERSION - For large arrays
// =============================================================================
// This function uses dyn_var parameters, which become parameters in generated C code
// The size is a runtime parameter (checked during execution)

static dyn_var<void> relu_loop(dyn_var<float*> arr, dyn_var<int> size) {
    dyn_var<int> i = 0;
    while (i < size) {
        if (arr[i] > 0.0f) {
            arr[i] = arr[i];
        } else {
            arr[i] = 0.0f;
        }
        i = i + 1;
    }
    return dyn_var<void>();
}

// =============================================================================
// MAIN - Generates code based on size
// =============================================================================

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: ./sample_relu <array_size>" << std::endl;
        return 1;
    }
    
    int size = std::atoi(argv[1]);
    
    builder::builder_context context;
    block::block::Ptr ast;
    
    if (size < 100) {
        // UNROLLED VERSION - For small arrays
        // Use lambda that captures 'size' from outer scope
        // The size is a compile-time constant (loop gets unrolled)
        
        ast = context.extract_function_ast(
            [size](dyn_var<float*> arr) -> dyn_var<void> {
                // static_var loop unrolls at code generation time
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
        // LOOP VERSION - For large arrays
        // Regular function with dyn_var parameters
        
        ast = context.extract_function_ast(relu_loop, "relu_large");
    }
    
    // Generate the C code
    block::c_code_generator::generate_code(ast, std::cout, 0);
    
    return 0;
}
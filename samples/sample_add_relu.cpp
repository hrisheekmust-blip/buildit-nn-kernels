#include "blocks/c_code_generator.h"
#include "builder/builder.h"
#include "builder/builder_context.h"
#include "builder/dyn_var.h"
#include "builder/static_var.h"
#include <iostream>
#include <cstdlib>

using builder::dyn_var;
using builder::static_var;

static dyn_var<void> add_relu_loop(
    dyn_var<float*> A,
    dyn_var<float*> B,
    dyn_var<float*> output,
    dyn_var<int> size
) {
    dyn_var<int> j = 0;
    while (j < size) {
        dyn_var<float> temp = A[j] + B[j];
        if (temp > 0.0f) {
            output[j] = temp;
        } else {
            output[j] = 0.0f;
        }
        j = j + 1;
    }
    return dyn_var<void>();
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: ./sample_add_relu <array_size>" << std::endl;
        return 1;
    }
    
    int size = std::atoi(argv[1]);
    
    builder::builder_context context;
    
    if (size < 100) {
        std::cout << "// Generating unrolled version for size " << size << "\n";
        
        auto ast = context.extract_function_ast(
            [size](dyn_var<float*> A, dyn_var<float*> B, dyn_var<float*> output) -> dyn_var<void> {
                for (static_var<int> j = 0; j < size; j++) {
                    dyn_var<float> temp = A[j] + B[j];
                    if (temp > 0.0f) {
                        output[j] = temp;
                    } else {
                        output[j] = 0.0f;
                    }
                }
                return dyn_var<void>();
            },
            "add_relu"
        );
        
        block::c_code_generator::generate_code(ast, std::cout, 0);
        
    } else {
        std::cout << "// Generating loop version\n";
        auto ast = context.extract_function_ast(add_relu_loop, "add_relu");
        block::c_code_generator::generate_code(ast, std::cout, 0);
    }
    
    return 0;
}
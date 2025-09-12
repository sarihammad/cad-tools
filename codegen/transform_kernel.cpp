#include "transform_kernel.hpp"
#include "jit.hpp"
#include <iostream>
#include <cstring>

#ifdef CADTOOLS_LLVM_AVAILABLE
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Type.h>
#include <llvm/IR/Value.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/IR/Verifier.h>
#endif

namespace cad {
namespace codegen {

TransformKernelFunc generate_transform_kernel() {
#ifdef CADTOOLS_LLVM_AVAILABLE
    auto& jit_manager = JITManager::instance();
    if (!jit_manager.is_available()) {
        std::cerr << "JIT not available: " << jit_manager.get_session().get_error() << std::endl;
        return nullptr;
    }
    
    auto& jit_session = jit_manager.get_session();
    
    try {
        // Create LLVM context and module
        llvm::LLVMContext context;
        auto module = std::make_unique<llvm::Module>("transform_kernel", context);
        
        // Create function signature
        llvm::Type* float_type = llvm::Type::getFloatTy(context);
        llvm::Type* size_t_type = llvm::Type::getInt64Ty(context);
        llvm::Type* void_type = llvm::Type::getVoidTy(context);
        
        llvm::Type* float_ptr_type = llvm::PointerType::get(float_type, 0);
        
        std::vector<llvm::Type*> param_types = {
            float_ptr_type,  // in_xyz
            float_ptr_type,  // out_xyz
            size_t_type,     // n
            float_ptr_type   // mat4_col_major
        };
        
        llvm::FunctionType* func_type = llvm::FunctionType::get(void_type, param_types, false);
        llvm::Function* func = llvm::Function::Create(func_type, llvm::Function::ExternalLinkage, 
                                                     "jit_transform_positions", module.get());
        
        // Create basic block
        llvm::BasicBlock* entry_block = llvm::BasicBlock::Create(context, "entry", func);
        llvm::IRBuilder<> builder(entry_block);
        
        // Get function arguments
        auto args = func->args();
        llvm::Value* in_xyz = &*args.begin();
        llvm::Value* out_xyz = &*(args.begin() + 1);
        llvm::Value* n = &*(args.begin() + 2);
        llvm::Value* mat4 = &*(args.begin() + 3);
        
        // Create loop
        llvm::BasicBlock* loop_header = llvm::BasicBlock::Create(context, "loop_header", func);
        llvm::BasicBlock* loop_body = llvm::BasicBlock::Create(context, "loop_body", func);
        llvm::BasicBlock* loop_exit = llvm::BasicBlock::Create(context, "loop_exit", func);
        
        // Initialize loop counter
        llvm::Value* i = builder.CreateAlloca(size_t_type);
        builder.CreateStore(llvm::ConstantInt::get(size_t_type, 0), i);
        
        // Branch to loop header
        builder.CreateBr(loop_header);
        
        // Loop header
        builder.SetInsertPoint(loop_header);
        llvm::Value* i_val = builder.CreateLoad(size_t_type, i);
        llvm::Value* cmp = builder.CreateICmpULT(i_val, n);
        builder.CreateCondBr(cmp, loop_body, loop_exit);
        
        // Loop body
        builder.SetInsertPoint(loop_body);
        
        // Load input position (x, y, z)
        llvm::Value* i_3 = builder.CreateMul(i_val, llvm::ConstantInt::get(size_t_type, 3));
        llvm::Value* in_x_ptr = builder.CreateGEP(float_type, in_xyz, i_3);
        llvm::Value* in_y_ptr = builder.CreateGEP(float_type, in_xyz, 
                                                  builder.CreateAdd(i_3, llvm::ConstantInt::get(size_t_type, 1)));
        llvm::Value* in_z_ptr = builder.CreateGEP(float_type, in_xyz, 
                                                  builder.CreateAdd(i_3, llvm::ConstantInt::get(size_t_type, 2)));
        
        llvm::Value* x = builder.CreateLoad(float_type, in_x_ptr);
        llvm::Value* y = builder.CreateLoad(float_type, in_y_ptr);
        llvm::Value* z = builder.CreateLoad(float_type, in_z_ptr);
        
        // Load matrix elements (column-major)
        llvm::Value* m00 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 0)));
        llvm::Value* m10 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 1)));
        llvm::Value* m20 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 2)));
        llvm::Value* m30 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 3)));
        
        llvm::Value* m01 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 4)));
        llvm::Value* m11 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 5)));
        llvm::Value* m21 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 6)));
        llvm::Value* m31 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 7)));
        
        llvm::Value* m02 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 8)));
        llvm::Value* m12 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 9)));
        llvm::Value* m22 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 10)));
        llvm::Value* m32 = builder.CreateLoad(float_type, builder.CreateGEP(float_type, mat4, 
                                                                           llvm::ConstantInt::get(size_t_type, 11)));
        
        // Matrix multiplication (assuming w = 1)
        llvm::Value* out_x = builder.CreateFAdd(
            builder.CreateFAdd(
                builder.CreateFMul(m00, x),
                builder.CreateFMul(m01, y)
            ),
            builder.CreateFAdd(
                builder.CreateFMul(m02, z),
                m30  // translation x
            )
        );
        
        llvm::Value* out_y = builder.CreateFAdd(
            builder.CreateFAdd(
                builder.CreateFMul(m10, x),
                builder.CreateFMul(m11, y)
            ),
            builder.CreateFAdd(
                builder.CreateFMul(m12, z),
                m31  // translation y
            )
        );
        
        llvm::Value* out_z = builder.CreateFAdd(
            builder.CreateFAdd(
                builder.CreateFMul(m20, x),
                builder.CreateFMul(m21, y)
            ),
            builder.CreateFAdd(
                builder.CreateFMul(m22, z),
                m32  // translation z
            )
        );
        
        // Store output
        llvm::Value* out_x_ptr = builder.CreateGEP(float_type, out_xyz, i_3);
        llvm::Value* out_y_ptr = builder.CreateGEP(float_type, out_xyz, 
                                                  builder.CreateAdd(i_3, llvm::ConstantInt::get(size_t_type, 1)));
        llvm::Value* out_z_ptr = builder.CreateGEP(float_type, out_xyz, 
                                                  builder.CreateAdd(i_3, llvm::ConstantInt::get(size_t_type, 2)));
        
        builder.CreateStore(out_x, out_x_ptr);
        builder.CreateStore(out_y, out_y_ptr);
        builder.CreateStore(out_z, out_z_ptr);
        
        // Increment counter and branch back
        llvm::Value* i_inc = builder.CreateAdd(i_val, llvm::ConstantInt::get(size_t_type, 1));
        builder.CreateStore(i_inc, i);
        builder.CreateBr(loop_header);
        
        // Loop exit
        builder.SetInsertPoint(loop_exit);
        builder.CreateRetVoid();
        
        // Verify module
        if (llvm::verifyModule(*module, &llvm::errs())) {
            std::cerr << "Generated module failed verification" << std::endl;
            return nullptr;
        }
        
        // Add module to JIT
        if (!jit_session.add_module(std::move(module))) {
            std::cerr << "Failed to add module to JIT: " << jit_session.get_error() << std::endl;
            return nullptr;
        }
        
        // Lookup function
        auto func_ptr = jit_session.lookup<TransformKernelFunc>("jit_transform_positions");
        if (!func_ptr) {
            std::cerr << "Failed to lookup generated function: " << jit_session.get_error() << std::endl;
            return nullptr;
        }
        
        return func_ptr;
        
    } catch (const std::exception& e) {
        std::cerr << "Exception generating transform kernel: " << e.what() << std::endl;
        return nullptr;
    }
#else
    std::cerr << "LLVM not available - cannot generate JIT kernel" << std::endl;
    return nullptr;
#endif
}

void fallback_transform_positions(const float* in_xyz, float* out_xyz, size_t n, const float* mat4_col_major) {
    for (size_t i = 0; i < n; ++i) {
        size_t idx = i * 3;
        
        float x = in_xyz[idx];
        float y = in_xyz[idx + 1];
        float z = in_xyz[idx + 2];
        
        // Matrix multiplication (column-major, w = 1)
        out_xyz[idx] = mat4_col_major[0] * x + mat4_col_major[4] * y + mat4_col_major[8] * z + mat4_col_major[12];
        out_xyz[idx + 1] = mat4_col_major[1] * x + mat4_col_major[5] * y + mat4_col_major[9] * z + mat4_col_major[13];
        out_xyz[idx + 2] = mat4_col_major[2] * x + mat4_col_major[6] * y + mat4_col_major[10] * z + mat4_col_major[14];
    }
}

bool is_jit_available() {
    auto& jit_manager = JITManager::instance();
    return jit_manager.is_available();
}

std::string get_jit_error() {
    auto& jit_manager = JITManager::instance();
    return jit_manager.get_session().get_error();
}

} // namespace codegen
} // namespace cad

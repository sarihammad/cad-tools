#pragma once

#include <memory>
#include <string>
#include <functional>
#include <vector>

#ifdef CADTOOLS_LLVM_AVAILABLE
#include <llvm/ExecutionEngine/Orc/LLJIT.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/Function.h>
#include <llvm/Support/Error.h>
#endif

namespace cad {
namespace codegen {

class JITSession {
public:
    JITSession();
    ~JITSession();
    
    // Non-copyable, movable
    JITSession(const JITSession&) = delete;
    JITSession& operator=(const JITSession&) = delete;
    JITSession(JITSession&& other) noexcept;
    JITSession& operator=(JITSession&& other) noexcept;
    
    // Initialize JIT session
    bool initialize();
    
    // Check if JIT is available
    bool is_available() const noexcept;
    
    // Add module to JIT
    bool add_module(std::unique_ptr<llvm::Module> module);
    
    // Lookup symbol
    template<typename T>
    std::function<T> lookup(const std::string& name) {
        if (!is_available()) {
            return nullptr;
        }
        
        auto symbol = lookup_symbol(name);
        if (!symbol) {
            return nullptr;
        }
        
        return reinterpret_cast<T*>(symbol);
    }
    
    // Lookup raw symbol
    void* lookup_symbol(const std::string& name);
    
    // Get error message
    std::string get_error() const;
    
private:
#ifdef CADTOOLS_LLVM_AVAILABLE
    std::unique_ptr<llvm::orc::LLJIT> jit_;
    std::string error_message_;
#else
    bool available_ = false;
    std::string error_message_ = "LLVM not available";
#endif
};

// JIT manager singleton
class JITManager {
public:
    static JITManager& instance();
    
    JITSession& get_session();
    bool is_available() const;
    
private:
    JITManager() = default;
    std::unique_ptr<JITSession> session_;
    bool initialized_ = false;
};

} // namespace codegen
} // namespace cad

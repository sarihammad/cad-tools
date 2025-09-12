#include "jit.hpp"
#include <iostream>

#ifdef CADTOOLS_LLVM_AVAILABLE
#include <llvm/Support/TargetSelect.h>
#include <llvm/Support/Error.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#endif

namespace cad {
namespace codegen {

JITSession::JITSession() = default;

JITSession::~JITSession() = default;

JITSession::JITSession(JITSession&& other) noexcept
#ifdef CADTOOLS_LLVM_AVAILABLE
    : jit_(std::move(other.jit_)), error_message_(std::move(other.error_message_))
#else
#endif
{
#ifdef CADTOOLS_LLVM_AVAILABLE
    other.jit_ = nullptr;
#endif
    other.available_ = false;
    other.error_message_.clear();
}

JITSession& JITSession::operator=(JITSession&& other) noexcept {
    if (this != &other) {
#ifdef CADTOOLS_LLVM_AVAILABLE
        jit_ = std::move(other.jit_);
#endif
        error_message_ = std::move(other.error_message_);
        
#ifdef CADTOOLS_LLVM_AVAILABLE        
        other.jit_ = nullptr;
#endif
        other.error_message_.clear();
    }
    return *this;
}

bool JITSession::initialize() {
#ifdef CADTOOLS_LLVM_AVAILABLE
    try {
        // Initialize LLVM targets
        llvm::InitializeNativeTarget();
        llvm::InitializeNativeTargetAsmPrinter();
        llvm::InitializeNativeTargetAsmParser();
        
        // Create JIT instance
        auto jit_or_error = llvm::orc::LLJITBuilder().create();
        if (auto error = jit_or_error.takeError()) {
            error_message_ = "Failed to create LLJIT: " + llvm::toString(std::move(error));
            return false;
        }
        
        jit_ = std::move(*jit_or_error);
        return true;
    } catch (const std::exception& e) {
        error_message_ = "Exception during JIT initialization: " + std::string(e.what());
        return false;
    }
#else
    error_message_ = "LLVM not available - JIT disabled";
    return false;
#endif
}

bool JITSession::is_available() const noexcept {
#ifdef CADTOOLS_LLVM_AVAILABLE
    return jit_ != nullptr;
#else
    return false;
#endif
}

bool JITSession::add_module(std::unique_ptr<llvm::Module> module) {
#ifdef CADTOOLS_LLVM_AVAILABLE
    if (!jit_) {
        error_message_ = "JIT not initialized";
        return false;
    }
    
    try {
        auto error = jit_->addIRModule(llvm::orc::ThreadSafeModule(std::move(module), llvm::LLVMContext()));
        if (error) {
            error_message_ = "Failed to add module: " + llvm::toString(std::move(error));
            return false;
        }
        return true;
    } catch (const std::exception& e) {
        error_message_ = "Exception adding module: " + std::string(e.what());
        return false;
    }
#else
    error_message_ = "LLVM not available";
    return false;
#endif
}

void* JITSession::lookup_symbol(const std::string& name) {
#ifdef CADTOOLS_LLVM_AVAILABLE
    if (!jit_) {
        error_message_ = "JIT not initialized";
        return nullptr;
    }
    
    try {
        auto symbol_or_error = jit_->lookup(name);
        if (auto error = symbol_or_error.takeError()) {
            error_message_ = "Failed to lookup symbol: " + llvm::toString(std::move(error));
            return nullptr;
        }
        
        return symbol_or_error->getAddress();
    } catch (const std::exception& e) {
        error_message_ = "Exception looking up symbol: " + std::string(e.what());
        return nullptr;
    }
#else
    error_message_ = "LLVM not available";
    return nullptr;
#endif
}

std::string JITSession::get_error() const {
    return error_message_;
}

// JITManager implementation
JITManager& JITManager::instance() {
    static JITManager instance;
    return instance;
}

JITSession& JITManager::get_session() {
    if (!initialized_) {
        session_ = std::make_unique<JITSession>();
        if (session_->initialize()) {
            initialized_ = true;
        } else {
            std::cerr << "Failed to initialize JIT: " << session_->get_error() << std::endl;
        }
    }
    return *session_;
}

bool JITManager::is_available() const {
    return initialized_ && session_ && session_->is_available();
}

} // namespace codegen
} // namespace cad

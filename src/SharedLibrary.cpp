#include "SharedLibrary.h"
#include <stdexcept>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <dlfcn.h>
#endif

namespace calculator {

typedef double (*ExecFunc)(double);
typedef double (*ExecBinaryFunc)(double, double);
typedef const char* (*GetNameFunc)();
typedef int (*GetArityFunc)();

SharedLibrary::SharedLibrary(const std::string& path) : handle(nullptr), type(FunctionType::UNARY) {
    load(path);
}

SharedLibrary::~SharedLibrary() {
#ifdef _WIN32
    if (handle) FreeLibrary((HMODULE)handle);
#else
    if (handle) dlclose(handle);
#endif
}

SharedLibrary::SharedLibrary(SharedLibrary&& other) noexcept
    : handle(other.handle), name(std::move(other.name)), 
      unaryFunc(std::move(other.unaryFunc)), binaryFunc(std::move(other.binaryFunc)),
      type(other.type) {
    other.handle = nullptr;
}

SharedLibrary& SharedLibrary::operator=(SharedLibrary&& other) noexcept {
    if (this != &other) {
#ifdef _WIN32
        if (handle) FreeLibrary((HMODULE)handle);
#else
        if (handle) dlclose(handle);
#endif
        handle = other.handle;
        name = std::move(other.name);
        unaryFunc = std::move(other.unaryFunc);
        binaryFunc = std::move(other.binaryFunc);
        type = other.type;
        other.handle = nullptr;
    }
    return *this;
}

void SharedLibrary::load(const std::string& path) {
#ifdef _WIN32
    handle = LoadLibraryA(path.c_str());
    if (!handle) {
        throw std::runtime_error("Failed to load: " + path);
    }

    GetNameFunc getNameFunc = (GetNameFunc)GetProcAddress((HMODULE)handle, "getName");
    if (!getNameFunc) {
        FreeLibrary((HMODULE)handle);
        throw std::runtime_error("getName() not found in library");
    }

    GetArityFunc getArityFunc = (GetArityFunc)GetProcAddress((HMODULE)handle, "getArity");
    if (!getArityFunc) {
        FreeLibrary((HMODULE)handle);
        throw std::runtime_error("getArity() not found in library");
    }

    name = getNameFunc();
    int arity = getArityFunc();

    if (arity == 1) {
        ExecFunc execFunc = (ExecFunc)GetProcAddress((HMODULE)handle, "execute");
        if (!execFunc) {
            FreeLibrary((HMODULE)handle);
            throw std::runtime_error("execute() not found in library");
        }
        type = FunctionType::UNARY;
        unaryFunc = execFunc;
    } else if (arity == 2) {
        ExecBinaryFunc execFunc = (ExecBinaryFunc)GetProcAddress((HMODULE)handle, "execute");
        if (!execFunc) {
            FreeLibrary((HMODULE)handle);
            throw std::runtime_error("execute() not found in library");
        }
        type = FunctionType::BINARY;
        binaryFunc = execFunc;
    } else {
        FreeLibrary((HMODULE)handle);
        throw std::runtime_error("Unsupported arity: " + std::to_string(arity));
    }
#else
    handle = dlopen(path.c_str(), RTLD_LAZY);
    if (!handle) {
        throw std::runtime_error(std::string("Failed to load: ") + dlerror());
    }

    GetNameFunc getNameFunc = (GetNameFunc)dlsym(handle, "getName");
    if (!getNameFunc) {
        dlclose(handle);
        throw std::runtime_error("getName() not found in library");
    }

    GetArityFunc getArityFunc = (GetArityFunc)dlsym(handle, "getArity");
    if (!getArityFunc) {
        dlclose(handle);
        throw std::runtime_error("getArity() not found in library");
    }

    name = getNameFunc();
    int arity = getArityFunc();

    if (arity == 1) {
        ExecFunc execFunc = (ExecFunc)dlsym(handle, "execute");
        if (!execFunc) {
            dlclose(handle);
            throw std::runtime_error("execute() not found in library");
        }
        type = FunctionType::UNARY;
        unaryFunc = execFunc;
    } else if (arity == 2) {
        ExecBinaryFunc execFunc = (ExecBinaryFunc)dlsym(handle, "execute");
        if (!execFunc) {
            dlclose(handle);
            throw std::runtime_error("execute() not found in library");
        }
        type = FunctionType::BINARY;
        binaryFunc = execFunc;
    } else {
        dlclose(handle);
        throw std::runtime_error("Unsupported arity: " + std::to_string(arity));
    }
#endif
}

}

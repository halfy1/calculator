#include "PluginManager.h"
#include "SharedLibrary.h"
#include <iostream>
#include <stdexcept>

#ifdef _WIN32
    #include <windows.h>
#else
    #include <dirent.h>
#endif

namespace calculator {

PluginManager::PluginManager() = default;

PluginManager::~PluginManager() = default;

bool PluginManager::load(const std::string& dirPath) {
    int loaded = 0;
    
#ifdef _WIN32
    WIN32_FIND_DATAA findData;
    std::string searchPath = dirPath + "\\*.dll";
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);
    
    if (hFind == INVALID_HANDLE_VALUE) return false;

    do {
        std::string filename = findData.cFileName;
        try {
            auto lib = std::make_unique<SharedLibrary>(dirPath + "\\" + filename);
            if (lib->getType() == FunctionType::UNARY) {
                unaryFunctions[lib->getName()] = lib->getUnaryFunc();
            } else if (lib->getType() == FunctionType::BINARY) {
                binaryFunctions[lib->getName()] = lib->getBinaryFunc();
            }
            libraries.push_back(std::move(lib));
            loaded++;
        } catch (const std::exception& e) {
            std::cerr << "Error loading " << filename << ": " << e.what() << "\n";
        }
    } while (FindNextFileA(hFind, &findData));
    
    FindClose(hFind);
#else
    DIR* dir = opendir(dirPath.c_str());
    if (!dir) return false;

    struct dirent* entry;
    while ((entry = readdir(dir)) != nullptr) {
        std::string filename = entry->d_name;
        if (filename.find(".so") != std::string::npos) {
            try {
                auto lib = std::make_unique<SharedLibrary>(dirPath + "/" + filename);
                if (lib->getType() == FunctionType::UNARY) {
                    unaryFunctions[lib->getName()] = lib->getUnaryFunc();
                } else if (lib->getType() == FunctionType::BINARY) {
                    binaryFunctions[lib->getName()] = lib->getBinaryFunc();
                }
                libraries.push_back(std::move(lib));
                loaded++;
            } catch (const std::exception& e) {
                std::cerr << "Error loading " << filename << ": " << e.what() << "\n";
            }
        }
    }
    closedir(dir);
#endif

    return loaded > 0;
}

bool PluginManager::hasUnaryFunction(const std::string& name) const {
    return unaryFunctions.find(name) != unaryFunctions.end();
}

bool PluginManager::hasBinaryFunction(const std::string& name) const {
    return binaryFunctions.find(name) != binaryFunctions.end();
}

double PluginManager::callUnary(const std::string& name, double arg) {
    auto it = unaryFunctions.find(name);
    if (it == unaryFunctions.end()) {
        throw std::runtime_error("Unknown function: " + name);
    }
    return it->second(arg);
}

double PluginManager::callBinary(const std::string& name, double a, double b) {
    auto it = binaryFunctions.find(name);
    if (it == binaryFunctions.end()) {
        throw std::runtime_error("Unknown operator: " + name);
    }
    return it->second(a, b);
}

}

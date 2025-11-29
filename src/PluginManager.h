#pragma once

#include <string>
#include <map>
#include <functional>
#include <memory>
#include <vector>

namespace calculator {

class SharedLibrary;
typedef std::function<double(double)> MathFunc;
typedef std::function<double(double, double)> BinaryFunc; 

class PluginManager {
public:
    PluginManager();
    ~PluginManager();

    PluginManager(const PluginManager&) = delete;
    PluginManager& operator=(const PluginManager&) = delete;

    PluginManager(PluginManager &&) noexcept = default;
    PluginManager& operator=(PluginManager &&) = delete;

    bool load(const std::string& dirPath);

    bool hasUnaryFunction(const std::string& name) const;
    bool hasBinaryFunction(const std::string& name) const;
    double callUnary(const std::string& name, double arg);
    double callBinary(const std::string& name, double a, double b);

private:
    std::vector<std::unique_ptr<SharedLibrary>> libraries;
    
    std::map<std::string, MathFunc> unaryFunctions;
    std::map<std::string, BinaryFunc> binaryFunctions;
};

}
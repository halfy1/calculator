#pragma once

#include <string>
#include <functional>
#include <memory>

namespace calculator {

typedef std::function<double(double)> MathFunc;
typedef std::function<double(double, double)> BinaryFunc;

enum class FunctionType {
    UNARY = 1,
    BINARY = 2
};

class SharedLibrary {
public:
    SharedLibrary(const std::string& path);
    ~SharedLibrary();

    SharedLibrary(const SharedLibrary&) = delete;
    SharedLibrary& operator=(const SharedLibrary&) = delete;

    SharedLibrary(SharedLibrary&& other) noexcept;
    SharedLibrary& operator=(SharedLibrary&& other) noexcept;

    std::string getName() const { return name; }

    MathFunc getUnaryFunc() const { return unaryFunc; }
    BinaryFunc getBinaryFunc() const { return binaryFunc; }
    FunctionType getType() const { return type; }

private:
    void* handle;
    std::string name;

    MathFunc unaryFunc;
    BinaryFunc binaryFunc;
    FunctionType type;

    void load(const std::string& path);
};

}
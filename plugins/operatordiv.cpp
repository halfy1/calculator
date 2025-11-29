#include <cmath>
#include <stdexcept>
#ifdef _WIN32
    #define EXPORT __declspec(dllexport)
#else
    #define EXPORT
#endif
extern "C" {
    EXPORT double execute(double a, double b) {
        if (std::fabs(b) < 1e-10) throw std::runtime_error("Division by zero");
        return a / b;
    }
    EXPORT const char* getName() { return "/"; }
    EXPORT int getArity() { return 2; }
}
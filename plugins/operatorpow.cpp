#include <cmath>
#ifdef _WIN32
    #define EXPORT __declspec(dllexport)
#else
    #define EXPORT
#endif
extern "C" {
    EXPORT double execute(double a, double b) { return std::pow(a, b); }
    EXPORT const char* getName() { return "^"; }
    EXPORT int getArity() { return 2; }
}
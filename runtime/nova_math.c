/**
 * Nova Math Library
 * Standard mathematical functions for the Nova language
 */

#include "nova_math.h"
#include <math.h>

// ============================================================================
// Trigonometric Functions
// ============================================================================

double nova_sin(double x) { return sin(x); }
double nova_cos(double x) { return cos(x); }
double nova_tan(double x) { return tan(x); }
double nova_asin(double x) { return asin(x); }
double nova_acos(double x) { return acos(x); }
double nova_atan(double x) { return atan(x); }
double nova_atan2(double y, double x) { return atan2(y, x); }

// ============================================================================
// Hyperbolic Functions
// ============================================================================

double nova_sinh(double x) { return sinh(x); }
double nova_cosh(double x) { return cosh(x); }
double nova_tanh(double x) { return tanh(x); }

// ============================================================================
// Exponential and Logarithmic Functions
// ============================================================================

double nova_exp(double x) { return exp(x); }
double nova_log(double x) { return log(x); }
double nova_log10(double x) { return log10(x); }
double nova_log2(double x) { return log2(x); }

// ============================================================================
// Power Functions
// ============================================================================

double nova_pow(double base, double exponent) { return pow(base, exponent); }
double nova_sqrt(double x) { return sqrt(x); }
double nova_cbrt(double x) { return cbrt(x); }

// ============================================================================
// Rounding Functions
// ============================================================================

double nova_floor(double x) { return floor(x); }
double nova_ceil(double x) { return ceil(x); }
double nova_round(double x) { return round(x); }
double nova_trunc(double x) { return trunc(x); }

// ============================================================================
// Absolute and Sign Functions
// ============================================================================

double nova_abs(double x) { return fabs(x); }
double nova_fabs(double x) { return fabs(x); }
int nova_abs_int(int x) { return x < 0 ? -x : x; }

// ============================================================================
// Min/Max Functions
// ============================================================================

double nova_min(double a, double b) { return a < b ? a : b; }
double nova_max(double a, double b) { return a > b ? a : b; }
int nova_min_int(int a, int b) { return a < b ? a : b; }
int nova_max_int(int a, int b) { return a > b ? a : b; }

// ============================================================================
// Miscellaneous Functions
// ============================================================================

double nova_fmod(double x, double y) { return fmod(x, y); }

double nova_clamp(double value, double min_val, double max_val) {
  if (value < min_val)
    return min_val;
  if (value > max_val)
    return max_val;
  return value;
}

double nova_lerp(double a, double b, double t) { return a + t * (b - a); }

double nova_degrees(double radians) { return radians * (180.0 / NOVA_PI); }

double nova_radians(double degrees) { return degrees * (NOVA_PI / 180.0); }

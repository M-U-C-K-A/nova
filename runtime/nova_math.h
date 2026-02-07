/**
 * Nova Math Library
 * Standard mathematical functions for the Nova language
 */

#ifndef NOVA_MATH_H
#define NOVA_MATH_H

// ============================================================================
// Constants
// ============================================================================

#define NOVA_PI 3.14159265358979323846
#define NOVA_E 2.71828182845904523536
#define NOVA_TAU 6.28318530717958647692
#define NOVA_PHI 1.61803398874989484820 // Golden ratio

// ============================================================================
// Trigonometric Functions
// ============================================================================

double nova_sin(double x);
double nova_cos(double x);
double nova_tan(double x);
double nova_asin(double x);
double nova_acos(double x);
double nova_atan(double x);
double nova_atan2(double y, double x);

// ============================================================================
// Hyperbolic Functions
// ============================================================================

double nova_sinh(double x);
double nova_cosh(double x);
double nova_tanh(double x);

// ============================================================================
// Exponential and Logarithmic Functions
// ============================================================================

double nova_exp(double x);
double nova_log(double x);   // Natural logarithm
double nova_log10(double x); // Base-10 logarithm
double nova_log2(double x);  // Base-2 logarithm

// ============================================================================
// Power Functions
// ============================================================================

double nova_pow(double base, double exp);
double nova_sqrt(double x);
double nova_cbrt(double x); // Cube root

// ============================================================================
// Rounding Functions
// ============================================================================

double nova_floor(double x);
double nova_ceil(double x);
double nova_round(double x);
double nova_trunc(double x);

// ============================================================================
// Absolute and Sign Functions
// ============================================================================

double nova_abs(double x);
double nova_fabs(double x);
int nova_abs_int(int x);

// ============================================================================
// Min/Max Functions
// ============================================================================

double nova_min(double a, double b);
double nova_max(double a, double b);
int nova_min_int(int a, int b);
int nova_max_int(int a, int b);

// ============================================================================
// Miscellaneous Functions
// ============================================================================

double nova_fmod(double x, double y); // Floating-point modulo
double nova_clamp(double value, double min_val, double max_val);
double nova_lerp(double a, double b, double t); // Linear interpolation
double nova_degrees(double radians);
double nova_radians(double degrees);

#endif // NOVA_MATH_H

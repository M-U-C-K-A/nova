/**
 * Nova Runtime - Core runtime support
 */

#ifndef NOVA_RUNTIME_H
#define NOVA_RUNTIME_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// ============================================================================
// ANSI Color Codes
// ============================================================================

typedef enum {
  COLOR_WHITE = -1,  // Default/White (no color)
  COLOR_DEFAULT = 0, // Blue
  COLOR_SUCCESS,     // Green
  COLOR_WARNING,     // Orange/Yellow
  COLOR_ERROR,       // Red
  COLOR_INFO,        // Cyan
  COLOR_MUTED,       // Gray
} NovaColor;

// Date formats for log
typedef enum {
  DATE_NONE = -1, // No date shown
  DATE_EU = 0,    // DD/MM/YYYY HH:MM:SS
  DATE_US,        // MM/DD/YYYY HH:MM:SS
  DATE_ISO,       // YYYY-MM-DD HH:MM:SS
  DATE_TIMESTAMP, // Unix timestamp
} NovaDateFormat;

// ============================================================================
// Garbage Collector
// ============================================================================

typedef struct NovaObject NovaObject;

typedef enum {
  OBJ_STRING,
  OBJ_ARRAY,
  OBJ_INSTANCE,
} NovaObjectType;

struct NovaObject {
  NovaObjectType type;
  bool marked;
  int ref_count;
  NovaObject *next;
};

// GC Functions
void nova_gc_init(void);
void nova_gc_shutdown(void);
void *nova_gc_alloc(size_t size, NovaObjectType type);
void nova_gc_retain(void *ptr);
void nova_gc_release(void *ptr);
void nova_gc_collect(void);

// ============================================================================
// String Type
// ============================================================================

typedef struct {
  NovaObject header;
  size_t length;
  char *data;
} NovaString;

NovaString *nova_string_new(const char *str);
NovaString *nova_string_concat(NovaString *a, NovaString *b);
bool nova_string_equals(NovaString *a, NovaString *b);
int nova_string_compare(NovaString *a, NovaString *b);
void nova_string_print(NovaString *str);

// ============================================================================
// Array Type
// ============================================================================

typedef struct {
  NovaObject header;
  size_t length;
  size_t capacity;
  void **data;
} NovaArray;

NovaArray *nova_array_new(size_t initial_capacity);
void nova_array_push(NovaArray *arr, void *value);
void *nova_array_get(NovaArray *arr, size_t index);
void nova_array_set(NovaArray *arr, size_t index, void *value);
size_t nova_array_length(NovaArray *arr);

// ============================================================================
// Built-in Functions - Print (basic, default white)
// ============================================================================

void print(NovaString *str);
void print_c(NovaString *str, NovaColor color); // With color
void println(NovaString *str);
void println_c(NovaString *str, NovaColor color);

// Print any value (default white)
void print_int(int64_t value);
void print_int_c(int64_t value, NovaColor color);
void print_float(double value);
void print_float_c(double value, NovaColor color);
void print_bool(bool value);
void print_bool_c(bool value, NovaColor color);

// ============================================================================
// Built-in Functions - Log (flexible, works with any type)
// ============================================================================

// String log variants
void log_str(NovaString *str);
void log_str_c(NovaString *str, NovaColor color);
void log_str_d(NovaString *str, NovaDateFormat format);
void log_str_dc(NovaString *str, NovaDateFormat format, NovaColor color);

// Int log variants
void log_int(int64_t value);
void log_int_c(int64_t value, NovaColor color);
void log_int_d(int64_t value, NovaDateFormat format);
void log_int_dc(int64_t value, NovaDateFormat format, NovaColor color);

// Float log variants
void log_float(double value);
void log_float_c(double value, NovaColor color);
void log_float_d(double value, NovaDateFormat format);
void log_float_dc(double value, NovaDateFormat format, NovaColor color);

// Bool log variants
void log_bool(bool value);
void log_bool_c(bool value, NovaColor color);
void log_bool_d(bool value, NovaDateFormat format);
void log_bool_dc(bool value, NovaDateFormat format, NovaColor color);

// Array printing
void log_array_int(int64_t *arr, size_t length);
void print_array_int(int64_t *arr, size_t length);

// Sort wrapper (calls nova_sort_int_inplace)
void sort(int64_t *input, int64_t *output, size_t length, int algo);

// Convenience shortcuts (string only, ISO date)
void log_info(NovaString *str);
void log_success(NovaString *str);
void log_warning(NovaString *str);
void log_error(NovaString *str);

// ============================================================================
// Built-in Functions - Conversion
// ============================================================================

NovaString *int_to_string(int64_t value);
NovaString *float_to_string(double value);
NovaString *bool_to_string(bool value);
NovaString *input(const char *prompt);

#endif // NOVA_RUNTIME_H

/**
 * Nova Runtime Implementation
 */

#include "nova_runtime.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ============================================================================
// ANSI Color Codes
// ============================================================================

#define ANSI_RESET "\033[0m"
#define ANSI_WHITE "\033[97m"
#define ANSI_BLUE "\033[34m"
#define ANSI_GREEN "\033[32m"
#define ANSI_YELLOW "\033[33m"
#define ANSI_RED "\033[31m"
#define ANSI_CYAN "\033[36m"
#define ANSI_GRAY "\033[90m"

static const char *get_ansi_color(NovaColor color) {
  switch (color) {
  case COLOR_WHITE:
    return ANSI_WHITE;
  case COLOR_DEFAULT:
    return ANSI_BLUE;
  case COLOR_SUCCESS:
    return ANSI_GREEN;
  case COLOR_WARNING:
    return ANSI_YELLOW;
  case COLOR_ERROR:
    return ANSI_RED;
  case COLOR_INFO:
    return ANSI_CYAN;
  case COLOR_MUTED:
    return ANSI_GRAY;
  default:
    return ANSI_WHITE;
  }
}

// ============================================================================
// Date/Time Helpers
// ============================================================================

static void get_formatted_date(char *buffer, size_t size,
                               NovaDateFormat format) {
  time_t now = time(NULL);
  struct tm *tm_info = localtime(&now);

  switch (format) {
  case DATE_EU:
    strftime(buffer, size, "%d/%m/%Y %H:%M:%S", tm_info);
    break;
  case DATE_US:
    strftime(buffer, size, "%m/%d/%Y %H:%M:%S", tm_info);
    break;
  case DATE_ISO:
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
    break;
  case DATE_TIMESTAMP:
    snprintf(buffer, size, "%ld", (long)now);
    break;
  default:
    buffer[0] = '\0';
    break;
  }
}

// ============================================================================
// Garbage Collector State
// ============================================================================

static NovaObject *gc_objects = NULL;
static size_t gc_allocated = 0;
static size_t gc_threshold = 1024 * 1024;

// ============================================================================
// GC Implementation
// ============================================================================

void nova_gc_init(void) {
  gc_objects = NULL;
  gc_allocated = 0;
}

void nova_gc_shutdown(void) {
  NovaObject *obj = gc_objects;
  while (obj) {
    NovaObject *next = obj->next;
    switch (obj->type) {
    case OBJ_STRING: {
      NovaString *str = (NovaString *)obj;
      free(str->data);
      break;
    }
    case OBJ_ARRAY: {
      NovaArray *arr = (NovaArray *)obj;
      free(arr->data);
      break;
    }
    default:
      break;
    }
    free(obj);
    obj = next;
  }
  gc_objects = NULL;
  gc_allocated = 0;
}

void *nova_gc_alloc(size_t size, NovaObjectType type) {
  NovaObject *obj = malloc(size);
  if (!obj) {
    fprintf(stderr, "Out of memory\n");
    exit(1);
  }
  obj->type = type;
  obj->marked = false;
  obj->ref_count = 1;
  obj->next = gc_objects;
  gc_objects = obj;
  gc_allocated += size;
  if (gc_allocated > gc_threshold) {
    nova_gc_collect();
  }
  return obj;
}

void nova_gc_retain(void *ptr) {
  if (ptr) {
    NovaObject *obj = (NovaObject *)ptr;
    obj->ref_count++;
  }
}

void nova_gc_release(void *ptr) {
  if (ptr) {
    NovaObject *obj = (NovaObject *)ptr;
    obj->ref_count--;
  }
}

void nova_gc_collect(void) {
  NovaObject **obj = &gc_objects;
  while (*obj) {
    if ((*obj)->ref_count <= 0) {
      NovaObject *unreached = *obj;
      *obj = unreached->next;
      switch (unreached->type) {
      case OBJ_STRING: {
        NovaString *str = (NovaString *)unreached;
        free(str->data);
        gc_allocated -= sizeof(NovaString);
        break;
      }
      case OBJ_ARRAY: {
        NovaArray *arr = (NovaArray *)unreached;
        free(arr->data);
        gc_allocated -= sizeof(NovaArray);
        break;
      }
      default:
        break;
      }
      free(unreached);
    } else {
      obj = &(*obj)->next;
    }
  }
  gc_threshold = gc_allocated * 2;
  if (gc_threshold < 1024 * 1024)
    gc_threshold = 1024 * 1024;
}

// ============================================================================
// String Implementation
// ============================================================================

NovaString *nova_string_new(const char *str) {
  NovaString *nova_str = nova_gc_alloc(sizeof(NovaString), OBJ_STRING);
  nova_str->length = strlen(str);
  nova_str->data = malloc(nova_str->length + 1);
  strcpy(nova_str->data, str);
  return nova_str;
}

NovaString *nova_string_concat(NovaString *a, NovaString *b) {
  size_t new_len = a->length + b->length;
  char *new_data = malloc(new_len + 1);
  strcpy(new_data, a->data);
  strcat(new_data, b->data);
  NovaString *result = nova_gc_alloc(sizeof(NovaString), OBJ_STRING);
  result->length = new_len;
  result->data = new_data;
  return result;
}

bool nova_string_equals(NovaString *a, NovaString *b) {
  if (a->length != b->length)
    return false;
  return strcmp(a->data, b->data) == 0;
}

int nova_string_compare(NovaString *a, NovaString *b) {
  return strcmp(a->data, b->data);
}

void nova_string_print(NovaString *str) { printf("%s", str->data); }

// ============================================================================
// Array Implementation
// ============================================================================

NovaArray *nova_array_new(size_t initial_capacity) {
  NovaArray *arr = nova_gc_alloc(sizeof(NovaArray), OBJ_ARRAY);
  arr->length = 0;
  arr->capacity = initial_capacity > 0 ? initial_capacity : 8;
  arr->data = malloc(sizeof(void *) * arr->capacity);
  return arr;
}

void nova_array_push(NovaArray *arr, void *value) {
  if (arr->length >= arr->capacity) {
    arr->capacity *= 2;
    arr->data = realloc(arr->data, sizeof(void *) * arr->capacity);
  }
  arr->data[arr->length++] = value;
}

void *nova_array_get(NovaArray *arr, size_t index) {
  if (index >= arr->length) {
    fprintf(stderr, "Array index out of bounds: %zu >= %zu\n", index,
            arr->length);
    exit(1);
  }
  return arr->data[index];
}

void nova_array_set(NovaArray *arr, size_t index, void *value) {
  if (index >= arr->length) {
    fprintf(stderr, "Array index out of bounds: %zu >= %zu\n", index,
            arr->length);
    exit(1);
  }
  arr->data[index] = value;
}

size_t nova_array_length(NovaArray *arr) { return arr->length; }

// ============================================================================
// Built-in Functions - Print (default white)
// ============================================================================

void print(NovaString *str) { printf("%s", str->data); }

void print_c(NovaString *str, NovaColor color) {
  printf("%s%s%s", get_ansi_color(color), str->data, ANSI_RESET);
}

void println(NovaString *str) { printf("%s\n", str->data); }

void println_c(NovaString *str, NovaColor color) {
  printf("%s%s%s\n", get_ansi_color(color), str->data, ANSI_RESET);
}

void print_int(int64_t value) { printf("%lld\n", (long long)value); }

void print_int_c(int64_t value, NovaColor color) {
  printf("%s%lld%s\n", get_ansi_color(color), (long long)value, ANSI_RESET);
}

void print_float(double value) { printf("%f\n", value); }

void print_float_c(double value, NovaColor color) {
  printf("%s%f%s\n", get_ansi_color(color), value, ANSI_RESET);
}

void print_bool(bool value) { printf("%s\n", value ? "true" : "false"); }

void print_bool_c(bool value, NovaColor color) {
  printf("%s%s%s\n", get_ansi_color(color), value ? "true" : "false",
         ANSI_RESET);
}

// ============================================================================
// Built-in Functions - Log (flexible)
// ============================================================================

// log(str) -> white, no date
void log_str(NovaString *str) { printf("%s\n", str->data); }

// log(str, color) -> colored, no date
void log_str_c(NovaString *str, NovaColor color) {
  printf("%s%s%s\n", get_ansi_color(color), str->data, ANSI_RESET);
}

// log(str, date) -> white, with date
void log_str_d(NovaString *str, NovaDateFormat format) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), format);
  printf("[%s] %s\n", date_buf, str->data);
}

// log(str, date, color) -> colored, with date
void log_str_dc(NovaString *str, NovaDateFormat format, NovaColor color) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), format);
  printf("%s[%s] %s%s\n", get_ansi_color(color), date_buf, str->data,
         ANSI_RESET);
}

// Convenience shortcuts (always ISO date)
void log_info(NovaString *str) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), DATE_ISO);
  printf("%s[%s] ℹ %s%s\n", ANSI_CYAN, date_buf, str->data, ANSI_RESET);
}

void log_success(NovaString *str) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), DATE_ISO);
  printf("%s[%s] ✓ %s%s\n", ANSI_GREEN, date_buf, str->data, ANSI_RESET);
}

void log_warning(NovaString *str) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), DATE_ISO);
  printf("%s[%s] ⚠ %s%s\n", ANSI_YELLOW, date_buf, str->data, ANSI_RESET);
}

void log_error(NovaString *str) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), DATE_ISO);
  printf("%s[%s] ✗ %s%s\n", ANSI_RED, date_buf, str->data, ANSI_RESET);
}

// ============================================================================
// Built-in Functions - Log Int
// ============================================================================

void log_int(int64_t value) { printf("%lld\n", (long long)value); }

void log_int_c(int64_t value, NovaColor color) {
  printf("%s%lld%s\n", get_ansi_color(color), (long long)value, ANSI_RESET);
}

void log_int_d(int64_t value, NovaDateFormat format) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), format);
  printf("[%s] %lld\n", date_buf, (long long)value);
}

void log_int_dc(int64_t value, NovaDateFormat format, NovaColor color) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), format);
  printf("%s[%s] %lld%s\n", get_ansi_color(color), date_buf, (long long)value,
         ANSI_RESET);
}

// ============================================================================
// Built-in Functions - Log Float
// ============================================================================

void log_float(double value) { printf("%f\n", value); }

void log_float_c(double value, NovaColor color) {
  printf("%s%f%s\n", get_ansi_color(color), value, ANSI_RESET);
}

void log_float_d(double value, NovaDateFormat format) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), format);
  printf("[%s] %f\n", date_buf, value);
}

void log_float_dc(double value, NovaDateFormat format, NovaColor color) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), format);
  printf("%s[%s] %f%s\n", get_ansi_color(color), date_buf, value, ANSI_RESET);
}

// ============================================================================
// Built-in Functions - Log Bool
// ============================================================================

void log_bool(bool value) { printf("%s\n", value ? "true" : "false"); }

void log_bool_c(bool value, NovaColor color) {
  printf("%s%s%s\n", get_ansi_color(color), value ? "true" : "false",
         ANSI_RESET);
}

void log_bool_d(bool value, NovaDateFormat format) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), format);
  printf("[%s] %s\n", date_buf, value ? "true" : "false");
}

void log_bool_dc(bool value, NovaDateFormat format, NovaColor color) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), format);
  printf("%s[%s] %s%s\n", get_ansi_color(color), date_buf,
         value ? "true" : "false", ANSI_RESET);
}

// ============================================================================
// Built-in Functions - Conversion
// ============================================================================

NovaString *int_to_string(int64_t value) {
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "%lld", (long long)value);
  return nova_string_new(buffer);
}

NovaString *float_to_string(double value) {
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "%g", value);
  return nova_string_new(buffer);
}

NovaString *bool_to_string(bool value) {
  return nova_string_new(value ? "true" : "false");
}

NovaString *input(const char *prompt) {
  printf("%s", prompt);
  char buffer[1024];
  if (fgets(buffer, sizeof(buffer), stdin)) {
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
      buffer[len - 1] = '\0';
    }
    return nova_string_new(buffer);
  }
  return nova_string_new("");
}

// ============================================================================
// Array Functions
// ============================================================================

#include "nova_sort.h"

void print_array_int(int64_t *arr, size_t length) {
  printf("[");
  for (size_t i = 0; i < length; i++) {
    if (i > 0)
      printf(", ");
    printf("%lld", arr[i]);
  }
  printf("]\n");
}

void log_array_int(int64_t *arr, size_t length) {
  char date_buf[64];
  get_formatted_date(date_buf, sizeof(date_buf), DATE_ISO);
  printf("[%s] ", date_buf);
  print_array_int(arr, length);
}

void sort(int64_t *input, int64_t *output, size_t length, int algo) {
  nova_sort_int(input, output, length, (NovaSortAlgorithm)algo);
}

/*
 * Sample C source file for visually checking syntax highlighting.
 * Covers: comments, preprocessor, macros, literals, types, operators,
 * pointers, arrays, structs/unions/enums, functions, control flow and labels.
 */

// Single-line comment.
/// Documentation-style line comment.
/**
 * Doxygen-style block comment.
 * @param value Input value.
 * @return Squared value.
 */

/* ===== Headers ===== */
#include <stdarg.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== Preprocessor and macros ===== */
#pragma mark - Macros

#define MAX_ITEMS 128
#define BUFFER_SIZE (MAX_ITEMS * 2)
#define SQUARE(x) ((x) * (x))
#define STRINGIFY_IMPL(x) #x
#define STRINGIFY(x) STRINGIFY_IMPL(x)
#define CONCAT_IMPL(a, b) a##b
#define CONCAT(a, b) CONCAT_IMPL(a, b)
#define LOG(fmt, ...) fprintf(stderr, fmt, __VA_ARGS__)
#define TYPE_NAME(x) _Generic((x), int: "int", double: "double", default: "other")
#define FEATURE_ENABLED 1
#define TEMP_MACRO 1
#undef TEMP_MACRO

#if defined(FEATURE_ENABLED) && FEATURE_ENABLED
#  define CONDITIONAL_VALUE 42
#elif 0
#  define CONDITIONAL_VALUE -1
#else
#  define CONDITIONAL_VALUE 0
#endif

#ifndef SAMPLE_C_GUARD
#  define SAMPLE_C_GUARD
#endif

#ifdef __GNUC__
#  pragma GCC diagnostic ignored "-Wunused-variable"
#endif

#if 0
#  error "This directive is disabled but shown for highlighting."
#endif

/* ===== Types ===== */
typedef int32_t StatusCode;
typedef uint32_t (*BinaryOp)(uint32_t, uint32_t);

typedef struct Node Node;
struct Node {
    int32_t data;
    struct Node *next;
};

typedef struct Point {
    int32_t x;
    int32_t y;
} Point;

struct Flags {
    unsigned int enabled : 1;
    unsigned int mode : 3;
    unsigned int reserved : 4;
};

union Value {
    int64_t integer;
    double floating;
    const char *text;
};

enum Color {
    COLOR_RED = 0,
    COLOR_GREEN,
    COLOR_BLUE
};

typedef enum State {
    STATE_IDLE,
    STATE_BUSY
} State;

typedef struct {
    uint8_t *data;
    size_t length;
    size_t capacity;
} Buffer;

typedef struct {
    size_t size;
    int items[];
} FlexArray;

_Static_assert(sizeof(int32_t) == 4, "int32_t must be 32-bit");

/* ===== Global variables ===== */
static const double PI = 3.14159265358979323846;
static const char *MESSAGE = "hello\tworld\n";
static const char CHAR_A = 'A';
static const char ESCAPED[] = "quote:\" backslash:\\ hex:\x41 octal:\101 unicode:\u4e2d";
static atomic_int g_counter = 0;
static _Thread_local int tls_value = 0;
static volatile int g_tick = 0;
static const bool FLAG = true;
static int g_table[4] = { [0] = 1, [2] = 3, [3] = 4 };
static _Alignas(16) char aligned_buffer[32];
extern int external_symbol;

/* ----- Storage duration examples (semantic token modifiers) ----- */
int global_counter = 0;            /* non-static global: variable.globalScope */
static int file_scope_counter = 0; /* static global: variable.fileScope */

static int next_sequence(void)
{
    static int static_local_counter = 0; /* static local: variable.static.functionScope */
    int stack_local_value = 1;           /* stack local: variable.functionScope */

    stack_local_value += static_local_counter++;
    return stack_local_value;
}

static inline int min_int(int a, int b)
{
    return a < b ? a : b;
}

/* ===== Functions ===== */
static int add(int a, int b)
{
    return a + b;
}

static uint32_t multiply(uint32_t a, uint32_t b)
{
    return a * b;
}

static int sum_variadic(int count, ...)
{
    va_list args;
    va_start(args, count);

    int total = 0;
    for (int i = 0; i < count; ++i) {
        total += va_arg(args, int);
    }

    va_end(args);
    return total;
}

static size_t copy_bytes(char *restrict dst, const char *restrict src, size_t limit)
{
    size_t count = strlen(src);
    if (count > limit) {
        count = limit;
    }
    memcpy(dst, src, count);
    return count;
}

static void log_message(const char *level, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    fprintf(stderr, "[%s] ", level);
    vfprintf(stderr, format, args);
    va_end(args);
}

int main(int argc, char **argv)
{
    (void)argv;

    /* ----- Numeric literals ----- */
    int decimal = 42;
    int hexadecimal = 0xFFu;
    int octal = 0755;
    int binary = 0b1010;
    long long separated = 1000000LL;
    unsigned long long mask = 0xFFULL;
    float single = 1.5f;
    double half = .5;
    double scientific = 1.25e-3;
    double hex_float = 0x1.8p3;

    /* ----- Character and string literals ----- */
    char letter = 'x';
    char newline = '\n';
    const char *text = "tab\tnewline\nquote\"backslash\\";
    const char *type = TYPE_NAME(decimal);

    /* ----- Operators ----- */
    int arithmetic = decimal + hexadecimal - octal * 2 / 3 % 5;
    int bitwise = ((decimal & 0x0F) | (hexadecimal << 1)) ^ ((~octal) >> 2);
    int logical = (decimal > 0 && hexadecimal != 0) || !(octal < 0);
    int comparison = (decimal == hexadecimal) + (decimal != octal)
                   + (decimal <= hexadecimal) + (decimal >= 0);
    int ternary = logical ? arithmetic : bitwise;

    decimal += 1;
    decimal -= 1;
    decimal *= 2;
    decimal /= 2;
    decimal %= 5;
    decimal &= 0xFF;
    decimal |= 0x01;    
    decimal ^= 0x02;
    decimal <<= 1;
    decimal >>= 1;

    int post_increment = decimal++;
    int pre_decrement = --decimal;

    int casted = (int)scientific;
    size_t point_size = sizeof(Point);
    size_t x_offset = offsetof(Point, x);

    /* ----- Pointers, structs, unions, enums and arrays ----- */
    Point origin = { .x = 0, .y = 0 };
    Point *point = &origin;
    point->x = 10;
    (*point).y = 20;

    Point copy = *point;
    Point compound = (Point){ .x = 1, .y = 2 };
    Point points[3] = { { 1, 2 }, { 3, 4 }, { 5, 6 } };
    int matrix[2][2] = { { 1, 0 }, { 0, 1 } };

    Node node = { .data = 7, .next = NULL };
    node.next = &node;

    struct Flags flags = { .enabled = 1, .mode = 2, .reserved = 0 };
    union Value value = { .integer = 64 };
    enum Color color = COLOR_GREEN;
    State state = STATE_IDLE;
    StatusCode status = 0;

    /* ----- Function pointers ----- */
    BinaryOp operation = multiply;
    uint32_t product = operation(3, 4);
    int (*adder)(int, int) = add;
    int sum = adder(2, 3);

    /* ----- Macros ----- */
    int squared = SQUARE(point->x);
    const char *name = STRINGIFY(sample);
    int CONCAT(var, 1) = CONDITIONAL_VALUE;
    log_message("info", "argc=%d name=%s\n", argc, name);

    /* ----- Control flow ----- */
    if (argc > 1) {
        LOG("extra argument: %s\n", argv[1]);
    } else if (argc == 1) {
        decimal = add(decimal, sum);
    } else {
        decimal = 0;
    }

    switch (color) {
        case COLOR_RED:
            decimal = 1;
            break;
        case COLOR_GREEN:
            decimal = sum_variadic(3, 1, 2, 3);
            break;
        default:
            break;
    }

    for (int i = 0; i < 3; i++) {
        if (i == 1) {
            continue;
        }
        if (i == 2) {
            break;
        }
    }

    int n = 0;
    while (n < 3) {
        n++;
    }

    do {
        n--;
    } while (n > 0);

    if (point_size > BUFFER_SIZE) {
        goto cleanup;
    }

    printf("%s %d %#x %p %c %zu %%\n",
           MESSAGE, decimal, (unsigned int)point_size, (void *)point,
           letter, x_offset);
    printf("type=%s FLAG=%d half=%.2f value=%lld\n",
           type, FLAG, half, (long long)value.integer);
    printf("copy=(%d,%d) compound=(%d,%d) points[0].x=%d matrix[1][1]=%d\n",
           copy.x, copy.y, compound.x, compound.y, points[0].x, matrix[1][1]);
    printf("node=%d flags.mode=%u product=%u sum=%d squared=%d var1=%d\n",
           node.data, flags.mode, product, sum, squared, var1);
    printf("binary=%d separated=%lld mask=%llu single=%f scientific=%g hex_float=%g\n",
           binary, separated, mask, single, scientific, hex_float);
    printf("state=%d status=%d tls=%d tick=%d ch=%c type=%s\n",
           state, status, tls_value, g_tick, newline, TYPE_NAME(letter));
    printf("post=%d pre=%d casted=%d ternary=%d comparison=%d bitwise=%d\n",
           post_increment, pre_decrement, casted, ternary, comparison, bitwise);
    printf("g_table=%d aligned=%d CHAR_A=%c PI=%.2f min=%d extern=%d\n",
           g_table[2], aligned_buffer[0], CHAR_A, PI,
           min_int(decimal, (int)point_size), external_symbol);

    char buffer[16];
    size_t copied = copy_bytes(buffer, "sample", sizeof(buffer));
    printf("copied=%zu buffer=%s\n", copied, buffer);

    global_counter++;
    file_scope_counter++;
    printf("global=%d file_static=%d seq=%d\n",
           global_counter, file_scope_counter, next_sequence());

cleanup:
    g_counter++;
    g_tick = g_counter;
    return status == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

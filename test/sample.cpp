/*
 * Sample C++ source file for visually checking syntax highlighting.
 * Covers: preprocessor, literals, namespaces, classes, inheritance, templates,
 * concepts, operators, lambdas, attributes, exceptions, coroutines and more.
 */

/* ===== Headers ===== */
#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>

#if __cplusplus >= 202002L
#  include <coroutine>
#endif

/* ===== Preprocessor and macros ===== */
#pragma mark - Macros

#define MAX_ITEMS 128
#define SQUARE(x) ((x) * (x))
#define STRINGIFY_IMPL(x) #x
#define STRINGIFY(x) STRINGIFY_IMPL(x)
#define CONCAT_IMPL(a, b) a##b
#define CONCAT(a, b) CONCAT_IMPL(a, b)
#define LOG(message) std::cout << (message) << '\n'

#if defined(DEBUG) && DEBUG > 0
#  define LOG_LEVEL 1
#else
#  define LOG_LEVEL 0
#endif

#ifndef SAMPLE_CPP_GUARD
#  define SAMPLE_CPP_GUARD
#endif

#define TEMP_MACRO 1
#undef TEMP_MACRO

#if 0
#  error "This directive is disabled but shown for highlighting."
#endif

extern "C" int c_api_function(int value);

/* ===== Namespaces, enums and aliases ===== */
namespace geometry {

inline namespace v1 {

enum class Status : std::uint8_t {
    Ok = 0,
    Error = 1
};

enum LegacyColor {
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE
};

using Size = std::size_t;
using Callback = void (*)(int);
typedef std::vector<int> IntVector;

/* ===== Classes and inheritance ===== */
/**
 * Abstract base class for shapes.
 * Supports virtual dispatch, runtime type information and **attributes**.
 */
class Shape {
public:
    explicit Shape(int id);
    virtual ~Shape() = default;
    virtual double area() const = 0;
    virtual void describe() const;
    int id() const noexcept { return id_; }
    [[nodiscard]] bool valid() const;
    static int count();
protected:
    int id_;
    mutable int query_count_ = 0;
    static int instance_count_;
};

int Shape::instance_count_ = 0;

Shape::Shape(int id) : id_(id) {}

void Shape::describe() const
{
    ++query_count_;
    std::cout << "Shape#" << id_ << " area=" << area()
              << " queries=" << query_count_ << '\n';
}

bool Shape::valid() const
{
    return id_ >= 0;
}

int Shape::count()
{
    return instance_count_;
}

class GeometryInspector;

class Rectangle final : public Shape {
public:
    Rectangle(double width, double height);
    ~Rectangle() override;
    double area() const override;
    Rectangle operator+(const Rectangle &other) const;
    bool operator==(const Rectangle &other) const;
    bool operator!=(const Rectangle &other) const;
    double operator[](std::size_t index) const;
    double operator()(double scale) const;
    explicit operator bool() const { return width_ > 0.0 && height_ > 0.0; }
    Rectangle &operator++();
    Rectangle operator++(int);
    friend std::ostream &operator<<(std::ostream &out, const Rectangle &rect);
    friend class GeometryInspector;
private:
    double width_;
    double height_;
};

Rectangle::Rectangle(double width, double height)
    : Shape(++instance_count_), width_(width), height_(height)
{
}

Rectangle::~Rectangle()
{
    --instance_count_;
}

double Rectangle::area() const
{
    return width_ * height_;
}

Rectangle Rectangle::operator+(const Rectangle &other) const
{
    return Rectangle(width_ + other.width_, height_ + other.height_);
}

bool Rectangle::operator==(const Rectangle &other) const
{
    return width_ == other.width_ && height_ == other.height_;
}

bool Rectangle::operator!=(const Rectangle &other) const
{
    return !(*this == other);
}

double Rectangle::operator[](std::size_t index) const
{
    return index == 0 ? width_ : height_;
}

double Rectangle::operator()(double scale) const
{
    return width_ * height_ * scale;
}

Rectangle &Rectangle::operator++()
{
    ++width_;
    ++height_;
    return *this;
}

Rectangle Rectangle::operator++(int)
{
    Rectangle copy = *this;
    ++(*this);
    return copy;
}

std::ostream &operator<<(std::ostream &out, const Rectangle &rect)
{
    out << "Rectangle(" << rect.width_ << ", " << rect.height_ << ")";
    return out;
}

class GeometryInspector {
public:
    static double widthOf(const Rectangle &rect)
    {
        return rect.width_;
    }
};

/* ===== Templates and concepts ===== */
template <typename T>
class Box {
public:
    explicit Box(T value) : value_(std::move(value)) {}
    const T &get() const { return value_; }
    template <typename U>
    Box<U> transform(U (*func)(const T &)) const;
private:
    T value_;
};

template <typename T>
template <typename U>
Box<U> Box<T>::transform(U (*func)(const T &)) const
{
    return Box<U>(func(value_));
}

template <typename T>
Box<T> make_box(T value)
{
    return Box<T>(std::move(value));
}

template <>
class Box<bool> {
public:
    explicit Box(bool value) : value_(value) {}
    bool get() const { return value_; }
private:
    bool value_;
};

#if __cplusplus >= 202002L
template <typename T>
concept Numeric = std::is_arithmetic_v<T>;

template <Numeric T>
T twice(T value)
{
    return value + value;
}

template <typename T>
requires requires(T value) { value + value; }
T twice_required(T value)
{
    return value + value;
}
#else
template <typename T>
T twice(T value)
{
    return value + value;
}
#endif

template <typename... Args>
void print_all(const Args &...args)
{
    ((std::cout << args << ' '), ...) << '\n';
}

template <typename Container>
using ValueType = typename Container::value_type;

template <typename T>
decltype(auto) forward_value(T &value)
{
    return (value);
}

/* ===== Coroutines ===== */
#if __cplusplus >= 202002L
struct Task {
    struct promise_type {
        Task get_return_object() { return Task{}; }
        std::suspend_never initial_suspend() noexcept { return {}; }
        std::suspend_never final_suspend() noexcept { return {}; }
        void return_void() noexcept {}
        void unhandled_exception() {}
    };
};

Task simple_coroutine(int value)
{
    std::cout << "coroutine value=" << value << '\n';
    co_await std::suspend_never{};
    co_return;
}

struct Generator {
    struct promise_type {
        int current = 0;
        Generator get_return_object() { return Generator{ this }; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        std::suspend_always yield_value(int value)
        {
            current = value;
            return {};
        }
        void return_void() noexcept {}
        void unhandled_exception() {}
    };

    std::coroutine_handle<promise_type> handle;

    explicit Generator(promise_type *promise)
        : handle(std::coroutine_handle<promise_type>::from_promise(*promise))
    {
    }

    ~Generator()
    {
        if (handle) {
            handle.destroy();
        }
    }
};

Generator count_up(int limit)
{
    for (int i = 0; i < limit; ++i) {
        co_yield i;
    }
    co_return;
}
#endif

} // namespace v1
} // namespace geometry

namespace geo = geometry::v1;
using geo::Box;
using geo::make_box;
#if __cplusplus >= 202002L
using geo::Numeric;
#endif
using geo::print_all;
using geo::Rectangle;
using geo::Shape;
using geo::Status;
using geo::twice;
using geo::ValueType;

/* ===== Free functions, attributes and modifiers ===== */
// Point in 2D space.
struct Point {
    int x;
    int y;
};

union RawValue {
    std::uint32_t bits;
    float value;
};

struct alignas(16) AlignedBlock {
    std::uint8_t bytes[16];
};

struct BitField {
    unsigned int flag : 1;
    unsigned int mode : 3;
};

constexpr long double operator""_km(long double value)
{
    return value * 1000.0L;
}

#if __cplusplus >= 202002L
consteval int compile_time_square(int value)
{
    return value * value;
}

constinit int global_initialized = compile_time_square(4);
#else
constexpr int compile_time_square(int value)
{
    return value * value;
}

constexpr int global_initialized = 16;
#endif
thread_local int tls_counter = 0;

// Storage duration examples for semantic highlighting.
int global_cpp_counter = 0;            // non-static global: variable.globalScope
static int file_scope_cpp_counter = 0; // static global: variable.fileScope

int next_sequence_value()
{
    static int static_local_value = 10; // static local: variable.static.functionScope
    int stack_local_value = 1;          // stack local: variable.functionScope

    stack_local_value += static_local_value++;
    return stack_local_value;
}

inline int inline_add(int a, int b)
{
    return a + b;
}

static int doubled(const int &value)
{
    return value * 2;
}

auto trailing_return(int value) -> int
{
    return value;
}

[[deprecated("use compute_v2 instead")]]
int compute(int value)
{
    constexpr int limit = 100;
    return std::clamp(value, 0, limit);
}

[[nodiscard]] int compute_v2(int value) noexcept
{
    constexpr int limit = 100;
    if constexpr (sizeof(int) >= 4) {
        return std::clamp(value, 0, limit);
    } else {
        return value;
    }
}

[[noreturn]] void fatal(const char *message)
{
    throw std::runtime_error(message);
}

/* ===== Main ===== */
int main(int argc, char **argv)
{
    using namespace geometry::v1;
    (void)argc;
    (void)argv;
    [[maybe_unused]] int unused_value = 0;

    static_assert(sizeof(Point) >= 8, "Point must contain two ints");
    Shape *empty_shape = nullptr;
    (void)empty_shape;

    /* ----- Numeric and string literals ----- */
    int decimal = 42;
    int hexadecimal = 0xFF;
    int octal = 0755;
    int binary = 0b1010;
    long long separated = 1'000'000LL;
    unsigned long long mask = 0xFFULL;
    float single = 1.5f;
    double scientific = 1.25e-3;
    double hex_float = 0x1.8p3;
    const char *text = "tab\tnewline\nquote\"backslash\\ hex:\x41 unicode:\u0041";
    const char *raw = R"(raw string: \n "quoted" no escapes)";
    const wchar_t *wide = L"wide";
    const auto *utf8 = u8"utf-8";
    const char16_t *utf16 = u"utf-16";
    const char32_t *utf32 = U"utf-32";
    auto distance = 12.0_km;
    std::cout << "octal=" << octal << " binary=" << binary
              << " separated=" << separated << " mask=" << mask
              << " single=" << single << " hex_float=" << hex_float
              << " distance=" << distance << '\n';
    (void)text;
    (void)raw;
    (void)wide;
    (void)utf8;
    (void)utf16;
    (void)utf32;

    /* ----- Namespaces, classes, inheritance and member access ----- */
    geo::Rectangle rect(3.0, 4.0);
    Rectangle other(1.0, 2.0);
    Shape *shape = &rect;
    Shape &shape_ref = rect;
    std::unique_ptr<Shape> owned = std::make_unique<Rectangle>(2.0, 5.0);
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::move(owned));

    Rectangle sum = rect + other;
    Rectangle before = rect++;
    Rectangle &after = ++rect;
    std::cout << sum << ' ' << before << ' ' << after << '\n';

    if (rect == other) {
        std::cout << "equal\n";
    } else if (rect != other) {
        std::cout << "different: " << rect[0] << ' '
                  << rect(2.0) << ' ' << GeometryInspector::widthOf(rect) << '\n';
    }

    if (auto *rectangle = dynamic_cast<Rectangle *>(shape)) {
        rectangle->describe();
    }
    double (Rectangle::*area_fn)() const = &Rectangle::area;
    double area_from_ptr = (rect.*area_fn)();
    std::cout << "type=" << typeid(*shape).name()
              << " area=" << shape_ref.area()
              << " area_from_ptr=" << area_from_ptr
              << " count=" << Shape::count()
              << " valid=" << rect.valid() << '\n';

    int casted = static_cast<int>(scientific);
    auto address = reinterpret_cast<std::uintptr_t>(&casted);
    const int &const_ref = const_cast<const int &>(casted);
    (void)address;
    (void)const_ref;

    int *array_new = new int[4];
    array_new[0] = 1;
    delete[] array_new;
    int *single_new = new int(5);
    delete single_new;

    /* ----- Templates, concepts and generic lambdas ----- */
    Status status = Status::Ok;
    bool is_ok = status == Status::Ok;
    std::cout << "twice=" << twice(21)
              << " ok=" << is_ok
              << " box=" << make_box(10).get()
              << " transformed=" << make_box(10).transform(doubled).get() << '\n';
#if __cplusplus >= 202002L
    std::cout << "required=" << twice_required(5) << '\n';
#endif

    Box<bool> flag_box(true);
    std::cout << "flag=" << flag_box.get() << '\n';
    print_all(1, 2.5, "three");

    ValueType<std::vector<int>> single_value = 0;
    int &referred = forward_value(single_value);
    referred = 3;

    auto capture_add = [&referred](int value) mutable -> int {
        referred += value;
        return referred;
    };
    auto multiply_all = [](auto a, auto b) { return a * b; };
    auto no_capture = [](int value) { return value + 1; };
    std::cout << capture_add(1) << ' '
              << multiply_all(2, 3) << ' '
              << no_capture(4) << '\n';

    /* ----- Structured bindings, optional and containers ----- */
    auto pair = std::make_pair(1, 2.5);
    auto [first, second] = pair;
    Point point{ 1, 2 };
    auto [px, py] = point;
    std::string_view view = "view";
    std::cout << first << ' ' << second << ' ' << px << ' ' << py
              << ' ' << view << '\n';

    std::optional<std::string> maybe = std::string("present");
    if (maybe.has_value()) {
        std::cout << *maybe << '\n';
    }

#if __cplusplus >= 202002L
    Point designated_point{ .x = 3, .y = 4 };
    std::cout << designated_point.x << ' ' << designated_point.y << '\n';
#endif

    std::array<int, 3> values = { 3, 1, 2 };
    std::sort(values.begin(), values.end());
    for (int value : values) {
        std::cout << value << ' ';
    }
    std::cout << '\n';

    BitField bitfield{ 1, 3 };
    AlignedBlock aligned{};
    RawValue raw_value{};
    raw_value.value = 1.0f;
    std::cout << bitfield.mode << ' ' << aligned.bytes[0]
              << ' ' << raw_value.value << '\n';

    /* ----- Macros and utility functions ----- */
    int squared = SQUARE(rect[0] != 0.0 ? 3 : 1);
    const char *name = STRINGIFY(sample);
    int CONCAT(var, 1) = LOG_LEVEL;
    std::cout << name << ' ' << squared << ' ' << var1 << ' '
              << inline_add(1, 2) << ' ' << trailing_return(3) << ' '
              << compile_time_square(3) << ' ' << global_initialized << ' '
              << tls_counter << '\n';
    LOG("macro log");

    ++global_cpp_counter;
    ++file_scope_cpp_counter;
    std::cout << "global=" << global_cpp_counter
              << " file_static=" << file_scope_cpp_counter
              << " seq=" << next_sequence_value() << '\n';

    /* ----- Control flow, alternative tokens and labels ----- */
    int i = 0;
    while (i < 3) {
        ++i;
    }
    do {
        --i;
    } while (i > 0);

    for (int k = 0; k < 3; ++k) {
        if (k == 1) {
            continue;
        }
        if (k == 2) {
            break;
        }
    }

    switch (status) {
        case Status::Ok:
            break;
        case Status::Error:
            break;
        default:
            break;
    }

    if ((decimal > 0 and hexadecimal != 0) or not false) {
        i = (decimal > 0) ? 1 : 0;
    } else {
        i = 0;
    }
    goto finished;

    /* ----- Exceptions ----- */
    try {
        if (i < 0) {
            fatal("negative");
        }
        throw std::runtime_error("demo exception");
    } catch (const std::exception &error) {
        std::cerr << "caught: " << error.what() << '\n';
    } catch (...) {
        std::cerr << "unknown exception\n";
    }

finished:
    std::cout << "alignof=" << alignof(Point)
              << " same=" << std::is_same_v<decltype(decimal), int>
              << " tls=" << ++tls_counter << '\n';
#if __cplusplus >= 202002L
    simple_coroutine(7);
    Generator generator = count_up(3);
    while (generator.handle && !generator.handle.done()) {
        generator.handle.resume();
        if (!generator.handle.done()) {
            std::cout << generator.handle.promise().current << ' ';
        }
    }
    std::cout << '\n';
#endif
    return compute_v2(5) == 5 ? 0 : 1;
}

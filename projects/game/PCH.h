using i8_t = char;
using i16_t = short;
using i32_t = int;
using i64_t = long long;
using u8_t = unsigned char;
using u16_t = unsigned short;
using u32_t = unsigned int;
using u64_t = unsigned long long;
using f32_t = float;
using f64_t = double;
using f128_t = long double;
using b8_t = bool;

#if defined(BUILD_UNIT_TESTS)
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#else
#define DOCTEST_CONFIG_DISABLE
#endif  // BUILD_UNIT_TESTS

#include <doctest/doctest.h>

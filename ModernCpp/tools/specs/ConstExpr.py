"""Test spec for the ConstExpr tutorial - see tools/check_lessons.py.

For every lesson: the minimum standard, the lesson file, and three things:
  fixes      (old, new) pairs that fix the "fix the compile error" exercises
  solutions  (old, new) pairs that complete the "complete the code" exercises
  todo       how many exercises stay red when only the fixes are applied
Each "old" text must occur exactly once in the lesson file.
"""

MAIN = "ConstExpr.cpp"

SPEC = {
 1: dict(std=11, file="L01_Cpp11_ConstVsConstexpr.h", todo=1,
   fixes=[("const float g = 9.81f;","constexpr float g = 9.81f;"),
          ("constexpr int x = read_number();","const int x = read_number();"),
          ("int size = 5;","constexpr int size = 5;")],
   solutions=[("constexpr int area = 0;   // TODO","constexpr int area = width * height;")]),
 2: dict(std=11, file="L02_Cpp11_ConstexprFunctions.h", todo=2,
   fixes=[("int square(int x) { return x * x; }","constexpr int square(int x) { return x * x; }"),
          ("int twice(int x) { return 2 * x; }","constexpr int twice(int x) { return 2 * x; }")],
   solutions=[("    return x;   // TODO\n","    return x < 0 ? -x : x;\n"),
              ("    return n;   // TODO\n","    return n <= 1 ? 1 : n * factorial(n - 1);\n")]),
 3: dict(std=11, file="L03_Cpp11_LiteralTypes.h", todo=1,
   fixes=[("    Size(int width, int height) : width_(width), height_(height) {}","    constexpr Size(int width, int height) : width_(width), height_(height) {}"),
          ("    int perimeter() const { return 2 * (width_ + height_); }","    constexpr int perimeter() const { return 2 * (width_ + height_); }")],
   solutions=[("        return *this;   // TODO\n","        return Size(width_ * factor, height_ * factor);\n")]),
 4: dict(std=14, file="L04_Cpp14_RelaxedConstexpr.h", todo=2,
   fixes=[("    void add() { ++count_; }","    constexpr void add() { ++count_; }")],
   solutions=[("constexpr int sum_to(int n)\n{\n    return n;   // TODO\n}","constexpr int sum_to(int n)\n{\n    int total = 0;\n    for (int i = 1; i <= n; ++i)\n        total += i;\n    return total;\n}"),
              ("constexpr int count_digits(int n)\n{\n    return n;   // TODO\n}","constexpr int count_digits(int n)\n{\n    int digits = 1;\n    while (n >= 10) {\n        n /= 10;\n        ++digits;\n    }\n    return digits;\n}")]),
 5: dict(std=17, file="L05_Cpp17_IfConstexpr.h", todo=1,
   fixes=[("    if (std::is_pointer_v<T>)","    if constexpr (std::is_pointer_v<T>)")],
   solutions=[('    return "?";   // TODO\n','    if constexpr (std::is_integral_v<T>)\n        return "integer";\n    else if constexpr (std::is_floating_point_v<T>)\n        return "floating point";\n    else\n        return "other";\n')]),
 6: dict(std=17, file="L06_Cpp17_ConstexprLambdas.h", todo=2,
   fixes=[("inline int times_three(int x) { return 3 * x; }","constexpr int times_three(int x) { return 3 * x; }")],
   solutions=[("    // TODO: a loop that stores i * i in a[i]\n","    for (std::size_t i = 0; i < a.size(); ++i)\n        a[i] = static_cast<int>(i * i);\n"),
              ("    return text.size() * 0;   // TODO\n","    std::size_t count = 0;\n    for (char c : text)\n        if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u')\n            ++count;\n    return count;\n")]),
 7: dict(std=20, file="L07_Cpp20_Consteval.h", todo=1,
   fixes=[("int side = 3;","constexpr int side = 3;"),
          ("constexpr int cube_plus_one(int x)","consteval int cube_plus_one(int x)")],
   solutions=[("    return p;   // TODO\n",'    if (p < 0 || p > 100)\n        throw "percent out of range";\n    return p;\n')]),
 8: dict(std=20, file="L08_Cpp20_Constinit.h", todo=0,
   fixes=[("constexpr int visits = 0;","constinit int visits = 0;"),
          ("inline int default_limit() { return 10 * 10; }","constexpr int default_limit() { return 10 * 10; }")],
   solutions=[]),
 9: dict(std=20, file="L09_Cpp20_IsConstantEvaluated.h", todo=2, fixes=[],
   solutions=[('    return "?";   // TODO\n','    return std::is_constant_evaluated() ? "compile time" : "runtime";\n'),
              ("    // TODO: count the call, but only at runtime\n","    if (!std::is_constant_evaluated())\n        ++runtime_calls;\n")]),
 10: dict(std=20, file="L10_Cpp20_ConstexprAllocation.h", todo=2,
   fixes=[("constexpr std::vector<int> kPrimes = first_primes();\nconstexpr std::size_t kPrimeCount = kPrimes.size();","constexpr std::size_t kPrimeCount = first_primes().size();")],
   solutions=[("    // TODO: push_back 1..n, then add up the elements\n    return static_cast<int>(numbers.size()) + n * 0;\n","    for (int i = 1; i <= n; ++i)\n        numbers.push_back(i);\n    int total = 0;\n    for (int x : numbers)\n        total += x;\n    return total;\n"),
              ('    // TODO: append "20"\n','    text += "20";\n')]),
 11: dict(std=23, file="L11_Cpp23_IfConsteval.h", todo=1,
   fixes=[("    if (std::is_constant_evaluated()) {\n        return checked_square(x);\n    }","    if consteval {\n        return checked_square(x);\n    }")],
   solutions=[('    return "?";   // TODO\n','    if consteval {\n        return "compile time";\n    } else {\n        return "runtime";\n    }\n')]),
 12: dict(std=23, file="L12_Cpp23_RelaxedRules.h", todo=2, fixes=[],
   solutions=[("    return m * 0;   // TODO\n","    static constexpr int kDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};\n    return kDays[m - 1];\n"),
              ("    // TODO: add 1 to the value inside box\n","    *box += 1;\n")]),
 13: dict(std=17, file="L13_Capstone.h", todo=3, fixes=[],
   solutions=[("    // TODO: keys[0] = 27.5; then each key = previous key * kSemitone\n","    keys[0] = 27.5;\n    for (std::size_t i = 1; i < keys.size(); ++i)\n        keys[i] = keys[i - 1] * kSemitone;\n"),
              ("    // TODO: mark 2..99 true, then for each prime i, set prime[2i], prime[3i] ... to false\n","    for (std::size_t i = 2; i < prime.size(); ++i)\n        prime[i] = true;\n    for (std::size_t i = 2; i < prime.size(); ++i)\n        if (prime[i])\n            for (std::size_t j = 2 * i; j < prime.size(); j += i)\n                prime[j] = false;\n"),
              ('    return "?";   // TODO\n','    switch (points) {\n    case 0: return "love";\n    case 1: return "15";\n    case 2: return "30";\n    case 3: return "40";\n    default: return "game";\n    }\n')]),
}

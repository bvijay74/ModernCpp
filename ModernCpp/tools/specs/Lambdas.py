"""Test spec for the Lambdas tutorial - see tools/check_lessons.py.

For every lesson: the minimum standard, the lesson file, and three things:
  fixes      (old, new) pairs that fix the "fix the compile error" exercises
  solutions  (old, new) pairs that complete the "complete the code" exercises
  todo       how many exercises stay red when only the fixes are applied
  conditional_fixes  (optional) the fix exercises sit behind a feature-test
                     macro, so the start state may legitimately build
Each "old" text must occur exactly once in the lesson file.
"""

MAIN = "Lambdas.cpp"

SPEC = {
 1: dict(std=11, file="L01_Cpp11_LambdaBasics.h", todo=1,
   fixes=[("[](int x) { return x > limit; }", "[limit](int x) { return x > limit; }"),
          ("    auto tick = [count]() { ++count; };", "    auto tick = [&count]() { ++count; };")],
   solutions=[("std::sort(scores.begin(), scores.end(), std::less<int>());   // TODO",
               "std::sort(scores.begin(), scores.end(), [](int a, int b) { return a > b; });")]),
 2: dict(std=11, file="L02_Cpp11_LambdaObjects.h", todo=2,
   fixes=[("    auto op = [](int a, int b) { return a + b; };", "    std::function<int(int, int)> op = [](int a, int b) { return a + b; };")],
   solutions=[("    return [] { return 0; };   // TODO", "    int n = 0;\n    return [n]() mutable { return ++n; };"),
              ('    const std::string grade = "?";   // TODO\n    (void)score;\n',
               '    const std::string grade = [score] {\n        if (score >= 90)\n            return "A";\n        if (score >= 75)\n            return "B";\n        return "C";\n    }();\n')]),
 3: dict(std=14, file="L03_Cpp14_GenericLambdas.h", todo=2,
   fixes=[("    auto twice = [](int x) { return x + x; };", "    auto twice = [](auto x) { return x + x; };")],
   solutions=[("    (void)b;\n    return a;   // TODO\n", "    return a < b ? b : a;\n"),
              ("    (void)tag;\n    return [](const std::string& text) { return text; };   // TODO",
               "    return [tag = std::move(tag)](const std::string& text) { return tag + text; };")]),
 4: dict(std=17, file="L04_Cpp17_CaptureThisOverloaded.h", todo=2, fixes=[],
   solutions=[("        return [this] { return points_; };   // TODO", "        return [*this] { return points_; };"),
              ("                          // TODO: a lambda for double\n",
               '                          [](double) { return std::string("double"); },\n')]),
 5: dict(std=20, file="L05_Cpp20_TemplateLambdas.h", todo=1,
   fixes=[("    auto total = [](const auto& values) {", "    auto total = []<typename T>(const std::vector<T>& values) {")],
   solutions=[("    std::set<std::string> words;   // TODO", "    std::set<std::string, decltype(by_length)> words;")]),
 6: dict(std=23, file="L06_Cpp23_RecursiveLambdas.h", todo=1, conditional_fixes=True,
   fixes=[("    auto fib = [](int n) -> int { return n < 2 ? n : fib(n - 1) + fib(n - 2); };",
           "    auto fib = [](this auto self, int n) -> int { return n < 2 ? n : self(n - 1) + self(n - 2); };")],
   solutions=[("    (void)self;\n    return n;   // TODO\n", "    return n < 10 ? n : n % 10 + self(n / 10);\n")]),
 7: dict(std=17, file="L07_Capstone.h", todo=3, fixes=[],
   solutions=[("    return integrate([](double x) { return 0 * x; }, 0.0, 1.0);   // TODO",
               "    return integrate([](double x) { return x * x; }, 0.0, 1.0);"),
              ("    (void)slope;\n    return integrate([](double x) { return 0 * x; }, 0.0, 2.0);   // TODO",
               "    return integrate([slope](double x) { return slope * x; }, 0.0, 2.0);"),
              ("    // TODO: board.subscribe(...) a lambda that adds 1 to points[winner]\n    (void)board;\n    (void)points;\n",
               "    board.subscribe([&points](const std::string& winner) { ++points[winner]; });\n"),
              ("              [](const Song& a, const Song& b) { return a.title < b.title; });   // TODO",
               "              [](const Song& a, const Song& b) {\n                  if (a.artist != b.artist)\n                      return a.artist < b.artist;\n                  return a.seconds < b.seconds;\n              });")]),
}

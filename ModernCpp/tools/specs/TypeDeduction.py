"""Test spec for the TypeDeduction tutorial - see tools/check_lessons.py.

For every lesson: the minimum standard, the lesson file, and three things:
  fixes      (old, new) pairs that fix the "fix the compile error" exercises
  solutions  (old, new) pairs that complete the "complete the code" exercises
  todo       how many exercises stay red when only the fixes are applied
  conditional_fixes  (optional) the fix exercises sit behind a feature-test
                     macro, so the start state may legitimately build
Each "old" text must occur exactly once in the lesson file.
"""

MAIN = "TypeDeduction.cpp"

SPEC = {
 1: dict(std=11, file="L01_Cpp11_Auto.h", todo=1,
   fixes=[("    auto count;\n    count = 0;\n", "    auto count = 0;\n"),
          ('    auto greeting = "Hello";', '    auto greeting = std::string("Hello");')],
   solutions=[("    auto first = players[0];   // TODO", "    auto& first = players[0];")]),
 2: dict(std=11, file="L02_Cpp11_Decltype.h", todo=0,
   fixes=[("decltype(a + b) add(T a, U b)", "auto add(T a, U b) -> decltype(a + b)"),
          ("std::is_same<decltype((x)), int>::value", "std::is_same<decltype((x)), int&>::value")],
   solutions=[]),
 3: dict(std=14, file="L03_Cpp14_ReturnTypeDeduction.h", todo=0,
   fixes=[("inline auto element(std::vector<int>& v, std::size_t i)", "inline decltype(auto) element(std::vector<int>& v, std::size_t i)"),
          ("        return 0;\n    double sum", "        return 0.0;\n    double sum")],
   solutions=[]),
 4: dict(std=17, file="L04_Cpp17_StructuredBindings.h", todo=2,
   fixes=[("    auto [player, points] = best;", "    auto [player, points, games] = best;")],
   solutions=[("    std::pair<int, int> range = min_max(values);   // TODO\n    (void)range;\n    int lo = 0;   // TODO\n    int hi = 0;   // TODO\n",
               "    auto [lo, hi] = min_max(values);\n"),
              ('    (void)table;\n    return "?";   // TODO\n',
               '    std::string best;\n    int best_points = -1;\n    for (const auto& [name, points] : table) {\n        if (points > best_points) {\n            best = name;\n            best_points = points;\n        }\n    }\n    return best;\n')]),
 5: dict(std=17, file="L05_Cpp17_CTAD.h", todo=0,
   fixes=[("    Interval comfort{18, 21.5};", "    Interval comfort{18.0, 21.5};"),
          ("// (the deduction guide goes here)\n",
           "template <typename It>\nBag(It first, It last) -> Bag<typename std::iterator_traits<It>::value_type>;\n")],
   solutions=[]),
 6: dict(std=20, file="L06_Cpp20_AbbreviatedTemplates.h", todo=1,
   fixes=[("    std::integral auto games = total_minutes / 90.0;", "    std::integral auto games = total_minutes / 90;")],
   solutions=[("inline int twice(int x)   // TODO", "inline auto twice(auto x)")]),
 7: dict(std=17, file="L07_Capstone.h", todo=3, fixes=[],
   solutions=[("    (void)results;\n    return 0;   // TODO\n",
               "    auto [wins, draws, losses] = tally(results);\n    (void)losses;\n    return 3 * wins + draws;\n"),
              ('    (void)notes;\n    return "?";   // TODO\n',
               '    std::string best;\n    double best_hz = 0.0;\n    for (const auto& [name, hz] : notes) {\n        if (hz > best_hz) {\n            best = name;\n            best_hz = hz;\n        }\n    }\n    return best;\n'),
              ("    return values.empty() ? T{} : values[0];   // TODO\n",
               "    double sum = 0.0;\n    for (const auto& v : values)\n        sum += v;\n    return values.empty() ? 0.0 : sum / values.size();\n")]),
}

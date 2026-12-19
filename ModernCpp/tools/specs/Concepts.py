"""Test spec for the Concepts tutorial - see tools/check_lessons.py.

For every lesson: the minimum standard, the lesson file, and three things:
  fixes      (old, new) pairs that fix the "fix the compile error" exercises
  solutions  (old, new) pairs that complete the "complete the code" exercises
  todo       how many exercises stay red when only the fixes are applied
  conditional_fixes  (optional) the fix exercises sit behind a feature-test
                     macro, so the start state may legitimately build
  fixed_warnings     (optional) warning texts allowed in the fixed state,
                     because the unsolved code is meant to cause them
Each "old" text must occur exactly once in the lesson file.
"""

MAIN = "Concepts.cpp"

SPEC = {
 1: dict(std=11, file="L01_Cpp11_Sfinae.h", todo=1,
   fixes=[("template <typename T, typename = typename std::enable_if<std::is_integral<T>::value>::type>",
           "template <typename T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>"),
          ("template <typename T, typename = typename std::enable_if<std::is_floating_point<T>::value>::type>",
           "template <typename T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>")],
   solutions=[("// TODO: template <typename T> auto has_size_test(int) -> decltype(...);\n",
               "template <typename T>\nauto has_size_test(int) -> decltype(std::declval<const T&>().size(), std::true_type{});\n")]),
 2: dict(std=20, file="L02_Cpp20_RequiresClauses.h", todo=1,
   fixes=[("// Fix the definition of Number.\nconcept Number =",
           "// Fix the definition of Number.\ntemplate <typename T>\nconcept Number =")],
   solutions=[("template <typename T>\nconst T& largest(", "template <typename T>\n    requires std::totally_ordered<T>\nconst T& largest(")]),
 3: dict(std=20, file="L03_Cpp20_RequiresExpressions.h", todo=2,
   fixes=[("    { s.perimeter() } -> double;", "    { s.perimeter() } -> std::convertible_to<double>;")],
   solutions=[("concept HasArea = true;   // TODO",
               "concept HasArea = requires(const T& s) {\n    { s.area() } -> std::convertible_to<double>;\n};"),
              ("concept Container = true;   // TODO",
               "concept Container = requires(const T& c) {\n    typename T::value_type;\n    c.size();\n    c.begin();\n};")]),
 4: dict(std=20, file="L04_Cpp20_Subsumption.h", todo=1,
   fixes=[("template <typename T>\n    requires std::is_integral_v<T>\nstd::string kind(T)\n{\n    return \"integer\";",
           "template <typename T>\n    requires std::integral<T>\nstd::string kind(T)\n{\n    return \"integer\";"),
          ("    requires std::is_integral_v<T> && std::is_signed_v<T>", "    requires std::signed_integral<T>")],
   solutions=[("// TODO: an overload for std::ranges::sized_range\n",
               "template <std::ranges::sized_range R>\nstd::string describe(const R& r)\n{\n    return \"a range of \" + std::to_string(std::ranges::size(r));\n}\n")]),
 5: dict(std=20, file="L05_Capstone.h", todo=3, fixes=[],
   solutions=[("concept Shape = true;   // TODO",
               "concept Shape = requires(const T& s) {\n    { s.area() } -> std::convertible_to<double>;\n    { s.perimeter() } -> std::convertible_to<double>;\n};"),
              ("    (void)shapes;\n    return 0.0;   // TODO\n",
               "    double sum = 0.0;\n    for (const S& s : shapes)\n        sum += s.area();\n    return sum;\n"),
              ("template <typename S>   // TODO\nstd::string report(", "template <Shape S>\nstd::string report(")]),
}

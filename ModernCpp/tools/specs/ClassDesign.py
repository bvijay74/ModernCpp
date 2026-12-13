"""Test spec for the ClassDesign tutorial - see tools/check_lessons.py.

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

MAIN = "ClassDesign.cpp"

SPEC = {
 1: dict(std=11, file="L01_Cpp11_DefaultDelete.h", todo=1,
   fixes=[("inline std::string print(Ticket ticket)", "inline std::string print(const Ticket& ticket)"),
          ("    Point(int px, int py) : x(px), y(py) {}\n\n    int x = 0;", "    Point() = default;\n    Point(int px, int py) : x(px), y(py) {}\n\n    int x = 0;")],
   solutions=[("    // TODO: forbid set_volume(double)\n", "    void set_volume(double) = delete;\n")]),
 2: dict(std=11, file="L02_Cpp11_OverrideFinal.h", todo=1,
   # exercise 2.2's unsolved Guitar::name() hides Instrument::name(): GCC and
   # Clang say so - that warning is part of the lesson
   fixed_warnings=["overloaded-virtual"],
   fixes=[('    std::string sound() override { return "boom"; }', '    std::string sound() const override { return "boom"; }'),
          ("struct GrandPiano : Piano {", "struct GrandPiano : Instrument {")],
   solutions=[('    std::string name() { return "guitar"; }   // TODO', '    std::string name() const override { return "guitar"; }')]),
 3: dict(std=11, file="L03_Cpp11_Constructors.h", todo=1,
   fixes=[("struct Waypoint : Point {\n", "struct Waypoint : Point {\n    using Point::Point;\n")],
   solutions=[("    explicit Clock(int h)\n    {\n        Clock(h, 0);   // TODO\n    }\n", "    explicit Clock(int h) : Clock(h, 0) {}\n")]),
 4: dict(std=11, file="L04_Cpp11_EnumClass.h", todo=1,
   fixes=[("enum Light { Red, Yellow, Green };\nenum Card { Red, Black };", "enum class Light { Red, Yellow, Green };\nenum class Card { Red, Black };"),
          ("    int code = chosen;", "    int code = static_cast<int>(chosen);")],
   solutions=[('    (void)suit;\n    return "?";   // TODO: a switch over the enumerators\n',
               '    switch (suit) {\n    case Suit::Clubs:\n        return "clubs";\n    case Suit::Diamonds:\n        return "diamonds";\n    case Suit::Hearts:\n        return "hearts";\n    case Suit::Spades:\n        return "spades";\n    }\n    return "?";\n')]),
 5: dict(std=20, file="L05_Cpp20_Spaceship.h", todo=1,
   fixes=[("    int minor;\n    int patch;\n};", "    int minor;\n    int patch;\n\n    auto operator<=>(const Version&) const = default;\n};")],
   solutions=[("    auto operator<=>(const Score&) const = default;   // TODO: compare by points only",
               "    std::strong_ordering operator<=>(const Score& other) const { return points <=> other.points; }")]),
 6: dict(std=20, file="L06_Cpp20_DesignatedInit.h", todo=1,
   fixes=[("    Camera() : zoom(1.0), angle(0) {}\n\n    double zoom;\n    int angle;", "    double zoom = 1.0;\n    int angle = 0;")],
   solutions=[("    return Window{};   // TODO", '    return Window{.title = "Game", .fullscreen = true};')]),
 7: dict(std=20, file="L07_Capstone.h", todo=3, fixes=[],
   solutions=[("struct Football : Sport {\n    // TODO\n};", "struct Football : Sport {\n    int points_for_win() const override { return 3; }\n};"),
              ("    bool operator<(const Note& other) const { return semitone < other.semitone; }   // TODO",
               "    auto operator<=>(const Note&) const = default;"),
              ("    (void)prices;\n    (void)currency;\n    return 0;   // TODO\n",
               "    long sum = 0;\n    for (const Price& p : prices)\n        if (p.currency == currency)\n            sum += p.cents;\n    return sum;\n")]),
}

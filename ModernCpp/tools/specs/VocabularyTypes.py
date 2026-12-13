"""Test spec for the VocabularyTypes tutorial - see tools/check_lessons.py.

For every lesson: the minimum standard, the lesson file, and three things:
  fixes      (old, new) pairs that fix the "fix the compile error" exercises
  solutions  (old, new) pairs that complete the "complete the code" exercises
  todo       how many exercises stay red when only the fixes are applied
  conditional_fixes  (optional) the fix exercises sit behind a feature-test
                     macro, so the start state may legitimately build
Each "old" text must occur exactly once in the lesson file.
"""

MAIN = "VocabularyTypes.cpp"

SPEC = {
 1: dict(std=17, file="L01_Cpp17_Optional.h", todo=2,
   fixes=[('    int age = find_age(ages, "Zoe");', '    int age = find_age(ages, "Zoe").value_or(0);')],
   solutions=[("        return 0;   // TODO\n", "        return std::nullopt;\n"),
              ('    (void)score;\n    return "?";   // TODO\n',
               '    if (score)\n        return "score " + std::to_string(*score);\n    return "no score";\n')]),
 2: dict(std=17, file="L02_Cpp17_Variant.h", todo=2,
   fixes=[("                          [](const Circle& c) { return 3.14159 * c.radius * c.radius; },\n",
           "                          [](const Circle& c) { return 3.14159 * c.radius * c.radius; },\n                          [](const Square& s) { return s.side * s.side; },\n")],
   solutions=[("    (void)shapes;\n    return 0;   // TODO\n",
               "    int circles = 0;\n    for (const Shape& shape : shapes)\n        if (std::holds_alternative<Circle>(shape))\n            ++circles;\n    return circles;\n"),
              ("    (void)shape;\n    return 0.0;   // TODO\n",
               "    if (const Square* s = std::get_if<Square>(&shape))\n        return s->side;\n    return 0.0;\n")]),
 3: dict(std=17, file="L03_Cpp17_StringViewAny.h", todo=2,
   fixes=[("    std::string copy = name;", "    std::string copy(name);")],
   solutions=[("    return text;   // TODO\n", "    return text.substr(0, text.find(' '));\n"),
              ("    (void)value;\n    return -1;   // TODO\n",
               "    if (const int* p = std::any_cast<int>(&value))\n        return *p;\n    return -1;\n")]),
 4: dict(std=20, file="L04_Cpp20_Span.h", todo=1,
   fixes=[("inline double average(std::span<double> values)", "inline double average(std::span<const double> values)")],
   solutions=[("    (void)values;\n    return 0;   // TODO\n",
               "    std::span<const int> tail = values.size() > 3 ? values.last(3) : values;\n    int sum = 0;\n    for (int v : tail)\n        sum += v;\n    return sum;\n")]),
 5: dict(std=23, file="L05_Cpp23_Expected.h", todo=2, conditional_fixes=True,
   fixes=[('    int rating = parse_rating("2100");', '    int rating = parse_rating("2100").value();')],
   solutions=[('            return 0;   // TODO: the error "not a number"\n', '            return std::unexpected("not a number");\n'),
              ("    return parse_rating(text);   // TODO\n", "    return parse_rating(text).transform([](int r) { return r + 100; });\n")]),
 6: dict(std=17, file="L06_Capstone.h", todo=3, fixes=[],
   solutions=[("        total += item.cents;   // TODO: apply the discount, if there is one\n",
               "        total += item.cents * (100 - item.discount_percent.value_or(0)) / 100;\n"),
              ("    (void)player;\n    (void)event;   // TODO\n",
               "    std::visit(overloaded{\n                   [&](const Move& m) { player.position += m.dx; },\n                   [&](const Attack& a) { player.health -= a.damage; },\n                   [&](const Heal& h) { player.health = std::min(100, player.health + h.amount); },\n               },\n               event);\n"),
              ("    (void)chord;\n    return 0;   // TODO\n",
               "    if (chord.empty())\n        return 0;\n    return 1 + static_cast<int>(std::count(chord.begin(), chord.end(), '-'));\n")]),
}

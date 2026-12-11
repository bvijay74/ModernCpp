"""Test spec for the Containers tutorial - see tools/check_lessons.py.

For every lesson: the minimum standard, the lesson file, and three things:
  fixes      (old, new) pairs that fix the "fix the compile error" exercises
  solutions  (old, new) pairs that complete the "complete the code" exercises
  todo       how many exercises stay red when only the fixes are applied
  conditional_fixes  (optional) the fix exercises sit behind a feature-test
                     macro, so the start state may legitimately build
Each "old" text must occur exactly once in the lesson file.
"""

MAIN = "Containers.cpp"

SPEC = {
 1: dict(std=11, file="L01_Cpp11_ArrayUnorderedMap.h", todo=1,
   fixes=[("    std::array<int> sides = {3, 4, 5};", "    std::array<int, 3> sides = {3, 4, 5};"),
          ("    std::unordered_map<Point, std::string> board;", "    std::unordered_map<Point, std::string, PointHash> board;")],
   solutions=[("        // TODO: count the word\n", "        ++counts[word];\n")]),
 2: dict(std=17, file="L02_Cpp17_MapInsertion.h", todo=3, fixes=[],
   solutions=[("    ratings[name] = rating;   // TODO\n    return true;              // TODO\n",
               "    return ratings.try_emplace(name, rating).second;\n"),
              ("    ratings[name] = rating;\n    return false;   // TODO: report whether name was new\n",
               "    auto [it, inserted] = ratings.insert_or_assign(name, rating);\n    (void)it;\n    return inserted;\n"),
              ("    for (auto [name, rating] : ratings)   // TODO", "    for (auto& [name, rating] : ratings)")]),
 3: dict(std=20, file="L03_Cpp20_ContainsErase.h", todo=3, fixes=[],
   solutions=[("    (void)ratings;\n    (void)name;\n    return false;   // TODO\n", "    return ratings.contains(name);\n"),
              ("    readings.erase(std::remove(readings.begin(), readings.end(), 0));   // TODO", "    std::erase(readings, 0);"),
              ("    (void)ratings;   // TODO\n", "    std::erase_if(ratings, [](const auto& entry) { return entry.second < 1000; });\n")]),
 4: dict(std=23, file="L04_Cpp23_Mdspan.h", todo=1, conditional_fixes=True,
   fixes=[("    return grid[1][2];", "    return grid[1, 2];")],
   solutions=[("    (void)grid;\n    (void)r;\n    return 0.0;   // TODO\n",
               "    double sum = 0.0;\n    for (std::size_t c = 0; c < grid.extent(1); ++c)\n        sum += grid[r, c];\n    return sum;\n")]),
 5: dict(std=17, file="L05_Capstone.h", todo=3, fixes=[],
   solutions=[("        (void)item;\n        return false;   // TODO\n",
               "        auto it = items_.find(item);\n        if (it == items_.end())\n            return false;\n        if (--it->second == 0)\n            items_.erase(it);\n        return true;\n"),
              ("    (void)points;\n    return {};   // TODO\n",
               "    std::vector<std::pair<std::string, int>> ranked(points.begin(), points.end());\n    std::sort(ranked.begin(), ranked.end(), [](const auto& a, const auto& b) { return a.second > b.second; });\n    std::vector<std::string> names;\n    for (std::size_t i = 0; i < ranked.size() && i < 3; ++i)\n        names.push_back(ranked[i].first);\n    return names;\n"),
              ("    (void)a;\n    (void)b;\n    return 0.0;   // TODO\n",
               "    double sum = 0.0;\n    for (const auto& [i, x] : a) {\n        auto it = b.find(i);\n        if (it != b.end())\n            sum += x * it->second;\n    }\n    return sum;\n")]),
}

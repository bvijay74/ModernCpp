// =============================================================================
// LESSON 1 [C++11]  std::array and the unordered containers
// =============================================================================
// std::array<T, N>  a fixed-size array that behaves like a container:
//                   .size(), .at(i) (checked), iterators, copy/compare with
//                   = and ==, no decay to a pointer. Same cost as T[N].
//
// std::unordered_map<Key, Value>  a hash table: lookup, insert and erase in
//                   constant time on average (std::map: logarithmic, but
//                   sorted). Also unordered_set, unordered_multimap/set.
//
//   std::unordered_map<std::string, int> ages;
//   ages["Ada"] = 36;          // operator[] inserts a default value if missing
//   ages.count("Bob")          // 0 or 1
//   ages.find("Bob")           // iterator, or ages.end()
//
// A key type needs a hash function (std::hash<Key>) and operator==.
// std::hash exists for the built-in types and std::string - for your own
// types you write one and pass it as the third template argument.
//
// YOUR TASKS
//   1.1, 1.3  fix the compile errors (the lesson builds only after both)
//   1.2       complete the code
//
// Explanations and solutions: docs/Lesson01_ArrayUnorderedMap.md
// =============================================================================
#pragma once

#include <array>
#include <cstddef>
#include <functional>
#include <sstream>
#include <string>
#include <unordered_map>

#include "../Tutorial.h"

namespace l01 {

// -----------------------------------------------------------------------------
// EXERCISE 1.1  [fix the compile error]
// -----------------------------------------------------------------------------
// A std::array needs its size in the type. Fix the declaration of sides.
int exercise_1_1()
{
    std::array<int> sides = {3, 4, 5};
    return sides[0] + sides[1] + sides[2];
}

// -----------------------------------------------------------------------------
// EXERCISE 1.2  [complete the code]
// -----------------------------------------------------------------------------
// Count how often each word occurs in the text (words are separated by
// spaces).
inline std::unordered_map<std::string, int> count_words(const std::string& text)
{
    std::unordered_map<std::string, int> counts;
    std::istringstream in(text);
    std::string word;
    while (in >> word) {
        // TODO: count the word
    }
    return counts;
}

// -----------------------------------------------------------------------------
// EXERCISE 1.3  [fix the compile error]
// -----------------------------------------------------------------------------
// Map grid positions to names. Point has operator==, and PointHash below
// knows how to hash a Point - but the map doesn't use it yet.
// Fix the type of the map.
struct Point {
    int x;
    int y;
};

inline bool operator==(const Point& a, const Point& b) { return a.x == b.x && a.y == b.y; }

struct PointHash {
    std::size_t operator()(const Point& p) const
    {
        return std::hash<int>()(p.x) * 31 + std::hash<int>()(p.y);
    }
};

inline std::string exercise_1_3()
{
    std::unordered_map<Point, std::string> board;
    board[Point{0, 0}] = "rook";
    board[Point{4, 0}] = "king";
    return board[Point{4, 0}];
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(1, 11, "std::array and the unordered containers");

    tut::exercise("1.1", "fix the compile error");
    tut::fixed("the perimeter of the 3-4-5 triangle: " + tut::str(exercise_1_1()));

    tut::exercise("1.2", "complete the code");
    std::unordered_map<std::string, int> counts = count_words("to be or not to be");
    bool ok = tut::check("counts[\"to\"]", counts["to"], 2);
    ok = tut::check("counts[\"not\"]", counts["not"], 1) && ok;
    if (!ok)
        tut::hint("++counts[word];   - operator[] starts a new word at 0");

    tut::exercise("1.3", "fix the compile error");
    tut::fixed("the piece at (4, 0): " + exercise_1_3());

    return tut::lesson_end(1, lastLesson);
}

} // namespace l01

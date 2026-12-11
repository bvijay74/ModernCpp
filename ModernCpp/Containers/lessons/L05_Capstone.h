// =============================================================================
// LESSON 5 [C++17]  capstone: choosing the container
// =============================================================================
// The right container makes the code short:
//   std::unordered_map  look up by key, order doesn't matter
//   std::map            look up by key, iterate in sorted order
//   std::vector         a sequence; sort it when you need an order
//
//   5.1  Games        an inventory: item -> count
//   5.2  Sports       a leaderboard: the top three players
//   5.3  Mathematics  sparse vectors: only the non-zero entries are stored
//
// YOUR TASKS: complete all three.
//
// Explanations and solutions: docs/Lesson05_Capstone.md
// =============================================================================
#pragma once

#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../Tutorial.h"

namespace l05 {

// -----------------------------------------------------------------------------
// EXERCISE 5.1  [complete the code]  Games: an inventory
// -----------------------------------------------------------------------------
// use(item): if the player has the item, take one away and return true; an
// item whose count reaches 0 disappears from the inventory. If the player
// doesn't have it, return false - and don't add it.
class Inventory {
public:
    void add(const std::string& item, int count) { items_[item] += count; }

    bool use(const std::string& item)
    {
        (void)item;
        return false;   // TODO
    }

    int count(const std::string& item) const
    {
        auto it = items_.find(item);
        return it == items_.end() ? 0 : it->second;
    }

    int kinds() const { return static_cast<int>(items_.size()); }

private:
    std::unordered_map<std::string, int> items_;
};

// -----------------------------------------------------------------------------
// EXERCISE 5.2  [complete the code]  Sports: the top three
// -----------------------------------------------------------------------------
// Return the names of the three players with the most points, best first.
// (An unordered_map has no order: copy it into a vector and sort that.)
inline std::vector<std::string> top_three(const std::unordered_map<std::string, int>& points)
{
    (void)points;
    return {};   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 5.3  [complete the code]  Mathematics: sparse vectors
// -----------------------------------------------------------------------------
// A sparse vector stores only its non-zero entries: index -> value.
// The dot product is the sum of a[i] * b[i] over the indices present in BOTH.
using Sparse = std::unordered_map<int, double>;

inline double dot(const Sparse& a, const Sparse& b)
{
    (void)a;
    (void)b;
    return 0.0;   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(5, 17, "capstone: choosing the container");

    tut::exercise("5.1", "Games: an inventory");
    Inventory bag;
    bag.add("potion", 2);
    bag.add("key", 1);
    bool ok = tut::check("use(\"potion\")", bag.use("potion") ? "used" : "not there", "used");
    ok = tut::check("potions left", bag.count("potion"), 1) && ok;
    ok = tut::check("use(\"key\")", bag.use("key") ? "used" : "not there", "used") && ok;
    ok = tut::check("use(\"sword\")", bag.use("sword") ? "used" : "not there", "not there") && ok;
    ok = tut::check("kinds of items left (potion)", bag.kinds(), 1) && ok;
    if (!ok)
        tut::hint("auto it = items_.find(item); if (it == items_.end()) return false; if (--it->second == 0) items_.erase(it); return true;");

    tut::exercise("5.2", "Sports: the top three");
    std::unordered_map<std::string, int> points = {{"Ana", 40}, {"Ben", 15}, {"Cy", 30}, {"Di", 50}, {"Ed", 0}};
    std::vector<std::string> best = top_three(points);
    ok = tut::check("number of names", static_cast<int>(best.size()), 3);
    if (best.size() == 3) {
        ok = tut::check("1st", best[0], "Di") && ok;
        ok = tut::check("2nd", best[1], "Ana") && ok;
        ok = tut::check("3rd", best[2], "Cy") && ok;
    }
    if (!ok)
        tut::hint("std::vector<std::pair<std::string, int>> v(points.begin(), points.end()); then sort by .second, descending");

    tut::exercise("5.3", "Mathematics: sparse vectors");
    Sparse a = {{0, 2.0}, {5, 3.0}, {1000, 1.5}};
    Sparse b = {{5, 4.0}, {7, 9.0}, {1000, 2.0}};
    if (!tut::check_near("dot(a, b) = 3*4 + 1.5*2", dot(a, b), 15.0))
        tut::hint("for (const auto& [i, x] : a) { auto it = b.find(i); if (it != b.end()) sum += x * it->second; }");

    return tut::lesson_end(5, lastLesson);
}

} // namespace l05

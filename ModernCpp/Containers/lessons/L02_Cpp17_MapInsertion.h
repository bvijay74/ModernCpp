// =============================================================================
// LESSON 2 [C++17]  inserting into maps, and structured bindings
// =============================================================================
// map[key] = value     inserts OR overwrites - and needs a default
//                      constructor for the value
// insert({key, value}) inserts only if the key is new; returns
//                      std::pair<iterator, bool> (bool: was it inserted?)
// C++17:
// try_emplace(key, args...)       like insert, but builds the value in
//                                 place - and only if the key is new
// insert_or_assign(key, value)    like map[key] = value, but also tells you
//                                 whether the key was new
//
// STRUCTURED BINDINGS (C++17) give names to the parts of a pair or struct:
//   auto [it, inserted] = scores.insert({"Ana", 30});
//   for (const auto& [name, score] : scores) ...
// `auto` makes COPIES; `auto&` binds to the elements themselves.
//
// YOUR TASKS
//   2.1, 2.2, 2.3  complete the code
//
// Explanations and solutions: docs/Lesson02_MapInsertion.md
// =============================================================================
#pragma once

#include <map>
#include <string>

#include "../Tutorial.h"

namespace l02 {

using Ratings = std::map<std::string, int>;

// -----------------------------------------------------------------------------
// EXERCISE 2.1  [complete the code]
// -----------------------------------------------------------------------------
// Register a new player with a rating. An existing player keeps the rating
// they have. Return true if the player was new.
inline bool register_player(Ratings& ratings, const std::string& name, int rating)
{
    ratings[name] = rating;   // TODO
    return true;              // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 2.2  [complete the code]
// -----------------------------------------------------------------------------
// Set the player's rating, whether they exist or not. Return true if the
// player was new.
inline bool set_rating(Ratings& ratings, const std::string& name, int rating)
{
    ratings[name] = rating;
    return false;   // TODO: report whether name was new
}

// -----------------------------------------------------------------------------
// EXERCISE 2.3  [complete the code]
// -----------------------------------------------------------------------------
// Give every player a bonus of 10 points. The loop runs, but nothing changes.
inline void add_bonus(Ratings& ratings)
{
    for (auto [name, rating] : ratings)   // TODO
        rating += 10;
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(2, 17, "inserting into maps, and structured bindings");

    tut::exercise("2.1", "complete the code");
    Ratings ratings;
    bool ok = tut::check("register_player(\"Ana\", 1500)", register_player(ratings, "Ana", 1500) ? "new" : "existing", "new");
    ok = tut::check("register_player(\"Ana\", 900)", register_player(ratings, "Ana", 900) ? "new" : "existing", "existing") && ok;
    ok = tut::check("Ana's rating", ratings["Ana"], 1500) && ok;
    if (!ok)
        tut::hint("return ratings.try_emplace(name, rating).second;");

    tut::exercise("2.2", "complete the code");
    ok = tut::check("set_rating(\"Ana\", 1600)", set_rating(ratings, "Ana", 1600) ? "new" : "existing", "existing");
    ok = tut::check("set_rating(\"Ben\", 1200)", set_rating(ratings, "Ben", 1200) ? "new" : "existing", "new") && ok;
    ok = tut::check("Ana's rating", ratings["Ana"], 1600) && ok;
    if (!ok)
        tut::hint("auto [it, inserted] = ratings.insert_or_assign(name, rating); return inserted;");

    tut::exercise("2.3", "complete the code");
    Ratings bonus = {{"Ana", 1500}, {"Ben", 1200}};
    add_bonus(bonus);
    ok = tut::check("Ana after the bonus", bonus["Ana"], 1510);
    ok = tut::check("Ben after the bonus", bonus["Ben"], 1210) && ok;
    if (!ok)
        tut::hint("auto [name, rating] copies each element - bind by reference");

    return tut::lesson_end(2, lastLesson);
}

} // namespace l02

// =============================================================================
// LESSON 6 [C++17]  capstone: say what the data really is
// =============================================================================
// Vocabulary types make a function's meaning visible in its types:
//   std::optional<T>        maybe a T
//   std::variant<A, B, C>   exactly one of A, B, C
//   std::string_view        some characters I only read
//
//   6.1  Economics  a checkout with optional discounts
//   6.2  Games      game events of different kinds, applied to a player
//   6.3  Music      counting the notes in a chord, without copying text
//
// YOUR TASKS: complete all three.
//
// Explanations and solutions: docs/Lesson06_Capstone.md
// =============================================================================
#pragma once

#include <algorithm>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

#include "../Tutorial.h"

namespace l06 {

// -----------------------------------------------------------------------------
// EXERCISE 6.1  [complete the code]  Economics: a checkout
// -----------------------------------------------------------------------------
// Each item has a price in cents and MAYBE a discount in percent. Return the
// total in cents, with each item's discount applied (price * (100 - discount)
// / 100); items without a discount cost their full price.
struct Item {
    std::string name;
    int cents;
    std::optional<int> discount_percent;
};

inline int checkout_total(const std::vector<Item>& items)
{
    int total = 0;
    for (const Item& item : items)
        total += item.cents;   // TODO: apply the discount, if there is one
    return total;
}

// -----------------------------------------------------------------------------
// EXERCISE 6.2  [complete the code]  Games: events
// -----------------------------------------------------------------------------
// An event is a Move (change the position by dx), an Attack (lose `damage`
// health) or a Heal (gain `amount` health, but never above 100).
// apply() must handle each kind of event.
struct Move {
    int dx;
};
struct Attack {
    int damage;
};
struct Heal {
    int amount;
};

using Event = std::variant<Move, Attack, Heal>;

struct Player {
    int position = 0;
    int health = 100;
};

template <class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};
template <class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

inline void apply(Player& player, const Event& event)
{
    (void)player;
    (void)event;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 6.3  [complete the code]  Music: notes in a chord
// -----------------------------------------------------------------------------
// A chord is written as note names separated by '-', e.g. "C-E-G".
// Return how many notes it has (0 for an empty string). Work on the
// string_view - no std::string copies.
inline int count_notes(std::string_view chord)
{
    (void)chord;
    return 0;   // TODO
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(6, 17, "capstone: say what the data really is");

    tut::exercise("6.1", "Economics: a checkout");
    std::vector<Item> basket = {{"book", 2000, 10}, {"pen", 150, std::nullopt}, {"bag", 5000, 50}};
    if (!tut::check("checkout_total(basket) = 1800 + 150 + 2500", checkout_total(basket), 4450))
        tut::hint("total += item.cents * (100 - item.discount_percent.value_or(0)) / 100;");

    tut::exercise("6.2", "Games: events");
    Player hero;
    std::vector<Event> events = {Move{3}, Attack{30}, Heal{10}, Move{-1}, Heal{50}};
    for (const Event& e : events)
        apply(hero, e);
    bool ok = tut::check("hero.position", hero.position, 2);
    ok = tut::check("hero.health (never above 100)", hero.health, 100) && ok;
    if (!ok)
        tut::hint("std::visit(overloaded{ [&](const Move& m) { player.position += m.dx; }, ... }, event);");

    tut::exercise("6.3", "Music: notes in a chord");
    ok = tut::check("count_notes(\"C-E-G\")", count_notes("C-E-G"), 3);
    ok = tut::check("count_notes(\"A\")", count_notes("A"), 1) && ok;
    ok = tut::check("count_notes(\"\")", count_notes(""), 0) && ok;
    if (!ok)
        tut::hint("empty -> 0; otherwise 1 + the number of '-' (std::count)");

    return tut::lesson_end(6, lastLesson);
}

} // namespace l06

# Lesson 6 [C++17]: capstone, say what the data really is

> Try the exercises in `lessons/L06_Capstone.h` first.
> This page explains the ideas, then gives the solutions, hidden until you
> click **Solution**.

## The idea

Vocabulary types put the meaning of the data into its type:

| The data is | Type |
|---|---|
| maybe there | `std::optional<T>` |
| exactly one of several kinds | `std::variant<A, B, C>` |
| text you only read | `std::string_view` |
| a value or an error | `std::expected<T, E>` (C++23) |

## 6.1 Economics: a checkout

Each item in the basket has a price in cents and *maybe* a discount in
percent: `std::optional<int>`.

**Your task:** Complete `checkout_total()`: add up the prices, applying each
item's discount (price × (100 − discount) / 100); items without a discount
cost their full price. The test basket totals 4450 cents.

<details>
<summary><b>Solution</b></summary>

```cpp
total += item.cents * (100 - item.discount_percent.value_or(0)) / 100;
```

`value_or(0)` makes "no discount" the same as a 0 % discount, so there is no
`if`.

</details>

## 6.2 Games: events

A game event is a `Move`, an `Attack` or a `Heal`: a `std::variant`. The
player's health never goes above 100.

**Your task:** Complete `apply()`: a `Move` changes the position by `dx`, an
`Attack` subtracts `damage` from the health, and a `Heal` adds `amount`, capped
at 100. The test applies five events and checks the position (2) and the
health (75): the first heal is capped at 100, then the attack and the
last heal bring it to 75.

<details>
<summary><b>Solution</b></summary>

```cpp
std::visit(overloaded{
               [&](const Move& m) { player.position += m.dx; },
               [&](const Attack& a) { player.health -= a.damage; },
               [&](const Heal& h) { player.health = std::min(100, player.health + h.amount); },
           },
           event);
```

The lambdas capture `player` by reference to change it. If a fourth event type
is added later, this `std::visit` stops compiling until it is handled.

</details>

## 6.3 Music: notes in a chord

A chord is written as note names separated by `-`, for example `"C-E-G"`.

**Your task:** Complete `count_notes()`: return the number of notes, 0 for an
empty string, working on the `string_view` without creating any
`std::string`.

<details>
<summary><b>Solution</b></summary>

```cpp
if (chord.empty())
    return 0;
return 1 + static_cast<int>(std::count(chord.begin(), chord.end(), '-'));
```

To get the note names themselves, loop with `find('-')`, `substr` and
`remove_prefix`: each name is a view into the original text.

</details>

## Ideas to extend it

- Return `std::expected<int, std::string>` from `checkout_total()` with an
  error for a discount above 100 %.
- Add a `Teleport { int to; }` event and watch the `std::visit` in `apply()`
  fail to compile until you handle it.
- Return the note names of a chord as a `std::vector<std::string_view>`.

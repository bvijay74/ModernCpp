# Lesson 7 [C++17]: capstone, let the types follow the data

> Try the exercises in `lessons/L07_Capstone.h` first.
> This page explains the ideas, then gives the solutions, hidden until you
> click **Solution**.

## The idea

Type deduction lets you name the values and leave the spelling of their
types to the compiler. The code gets shorter without becoming less type-safe.

## 7.1 Sports: league points

`tally()` counts the wins, draws and losses in a results string such as
`"WWDLW"` and returns them as a `std::tuple<int, int, int>`. A win is worth 3
points, a draw 1.

**Your task:** Complete `league_points()`: unpack the tuple with a structured
binding and return the points. The test checks `"WWDLW"` (10 points) and
`"DDL"` (2).

<details>
<summary><b>Solution</b></summary>

```cpp
auto [wins, draws, losses] = tally(results);
(void)losses;
return 3 * wins + draws;
```

All three parts need a name, even the unused one. `(void)losses;` keeps
compilers from warning about it; C++26 allows `_` for parts you ignore.

</details>

## 7.2 Music: the highest note

The table maps note names (`"A4"`, `"C5"`, …) to their frequencies in Hz.

**Your task:** Complete `highest_note()`: return the name of the note with the
highest frequency. The test expects `"C5"` (523.25 Hz).

<details>
<summary><b>Solution</b></summary>

```cpp
std::string best;
double best_hz = 0.0;
for (const auto& [name, hz] : notes) {
    if (hz > best_hz) {
        best = name;
        best_hz = hz;
    }
}
return best;
```

</details>

## 7.3 Mathematics: an average for any numbers

`average()` is a function template with a deduced return type. With
`T = int`, returning `T` would make the average of 1 and 2 equal to 1.

**Your task:** Complete `average()` so that it returns a `double` for any
element type: 1.5 for `{1, 2}`, 1.0 for `{0.5, 1.0, 1.5}`, and 0.0 for an
empty vector.

<details>
<summary><b>Solution</b></summary>

```cpp
double sum = 0.0;
for (const auto& v : values)
    sum += v;
return values.empty() ? 0.0 : sum / values.size();
```

Both branches of `?:` are `double`, so the deduced return type is `double` for
every `T`.

</details>

## Ideas to extend it

- Let `tally()` return a struct `Record { int wins, draws, losses; }`. The
  structured binding in `league_points()` doesn't change.
- Use `std::max_element` with a lambda in `highest_note()`.
- Constrain `average()` in C++20: `template <std::integral T>` or
  `requires std::is_arithmetic_v<T>`.

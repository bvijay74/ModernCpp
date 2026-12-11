# Lesson 7 [C++17]: capstone, passing behaviour around

> Try the exercises in `lessons/L07_Capstone.h` first.
> This page explains the ideas, then gives the solutions, hidden until you
> click **Solution**.

## The idea

Lambdas let you pass **behaviour** to code that runs it later, without
writing a class for each case:

| Receiver | Takes | Example |
|---|---|---|
| a template parameter `F f` | any callable, no overhead | `std::sort`, `integrate` |
| `std::function<...>` | any callable with that signature, stored | event listeners |

## 7.1 Mathematics: numerical integration

`integrate` evaluates `f` at many points and sums trapezoids. It never needs
to know which function it integrates.

**Your task:** Pass `integrate` two lambdas: one for f(x) = x² on [0, 1], and
one for f(x) = slope · x on [0, 2] that captures `slope`. The exact areas are
1/3 and 2 · slope.

<details>
<summary><b>Solution</b></summary>

```cpp
return integrate([](double x) { return x * x; }, 0.0, 1.0);
return integrate([slope](double x) { return slope * x; }, 0.0, 2.0);
```

The second lambda captures `slope`: the function being integrated depends on
a value only known at runtime.

</details>

## 7.2 Sports: a scoreboard with listeners

The scoreboard doesn't know who is interested in points. Listeners subscribe
a lambda; the scoreboard calls each of them.

**Your task:** In `count_points()`, subscribe a lambda to the scoreboard that
adds 1 to `points[winner]` for every point won. The test plays three points
and checks each player's total.

<details>
<summary><b>Solution</b></summary>

```cpp
board.subscribe([&points](const std::string& winner) { ++points[winner]; });
```

Capturing `points` by reference is safe here because `points` outlives the
scoreboard. If a listener could outlive what it captures, capture by value or
use a `weak_ptr` (SmartPointers lesson 4).

</details>

## 7.3 Music: sorting by two keys

A playlist is often sorted by more than one key: first by one property, then,
for songs that are equal in it, by another.

**Your task:** Replace the comparison lambda in `sort_playlist()`, so that
songs are ordered by artist (A to Z) and, for the same artist, from shortest
to longest.

<details>
<summary><b>Solution</b></summary>

```cpp
[](const Song& a, const Song& b) {
    if (a.artist != b.artist)
        return a.artist < b.artist;
    return a.seconds < b.seconds;
}
```

An equivalent, shorter form compares tuples:
`return std::tie(a.artist, a.seconds) < std::tie(b.artist, b.seconds);`.

</details>

## Ideas to extend it

- Integrate `std::sin` on `[0, π]` (exact: 2) by passing a lambda that calls
  it.
- Let the scoreboard return a subscription id, so a listener can unsubscribe.
- Sort the playlist with `std::stable_sort` by duration, then by artist, and
  compare with the two-key comparison.

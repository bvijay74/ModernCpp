# Lesson 4 [C++17]: structured bindings

> Try the exercises in `lessons/L04_Cpp17_StructuredBindings.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

A structured binding gives names to the parts of an object in one
declaration:

```cpp
auto [lo, hi] = min_max(values);             // a std::pair: .first, .second
for (const auto& [name, score] : table) ...  // each map entry: key, value
auto [x, y, z] = point;                      // a struct with 3 public members
auto [it, inserted] = m.insert({k, v});      // pair<iterator, bool>
```

It works for:

| Kind | Parts |
|---|---|
| `std::pair`, `std::tuple` | the elements, in order |
| `std::array<T, N>`, `T[N]` | the N elements |
| a struct/class whose non-static data members are all public (and in one class of the hierarchy) | the members, in declaration order |

The number of names must be exactly the number of parts: no skipping, no
extras. To ignore a part, give it a name anyway (C++26 will allow `_`).

### What the names refer to

`auto [a, b] = x;` creates one hidden variable (a copy of `x`), and `a` and
`b` are names for its parts:

- `auto [a, b] = x;` copies `x`; changing `a` doesn't change `x`;
- `auto& [a, b] = x;` refers to `x`; changing `a` changes `x`;
- `const auto& [a, b] = x;` is read-only with no copy, the usual choice in
  loops.

Structured bindings can't be captured by lambdas in C++17 (allowed since
C++20), and they can't be declared `constexpr` (C++26).

## Exercise 4.1: unpacking a pair

`spread()` gets the lowest and highest value as a `std::pair` from
`min_max()`, and should return their difference. The placeholders `lo` and
`hi` are 0.

**What you see:** a red `TODO` line `spread({4, 9, 1, 7}) = 0, expected 8`.

<details>
<summary><b>Solution</b></summary>

```cpp
auto [lo, hi] = min_max(values);
return hi - lo;
```

</details>

## Exercise 4.2: one name too few

`Score` has three members, `player`, `points` and `games`, but the binding
names only two, and the function then uses `games`.

**What you see:**

```
error: type 'Score' decomposes into 3 elements, but only 2 names were provided
```

<details>
<summary><b>Solution</b></summary>

```cpp
auto [player, points, games] = best;
```

</details>

## Exercise 4.3: looping over a map

`leader()` should return the name of the player with the most points. Loop
over the map with a structured binding for the key and the value.

**What you see:** a red `TODO` line `leader(table) = "?", expected "Ben"`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::string best;
int best_points = -1;
for (const auto& [name, points] : table) {
    if (points > best_points) {
        best = name;
        best_points = points;
    }
}
return best;
```

`std::max_element` with a lambda comparing `.second` does the same in one
call.

</details>

## Takeaways

- `auto [a, b, ...] = x;` names the parts of pairs, tuples, arrays and simple
  structs.
- The number of names must match the number of parts.
- `auto` copies, `auto&` refers, `const auto&` reads without copying.

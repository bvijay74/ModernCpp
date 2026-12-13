# Lesson 5 [C++20]: the three-way comparison operator `<=>`

> Try the exercises in `lessons/L05_Cpp20_Spaceship.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Before C++20, a fully comparable class needed six operators, `==`, `!=`, `<`,
`<=`, `>`, `>=`, usually written in terms of each other. C++20 needs at most
two, and often one line:

```cpp
struct Version {
    int major, minor, patch;
    auto operator<=>(const Version&) const = default;
};
```

- A **defaulted `<=>`** compares the base classes, then the members one by
  one in declaration order, and stops at the first difference
  (lexicographically, like words in a dictionary).
- A defaulted `<=>` also declares a **defaulted `==`**.
- The compiler **rewrites** the other operators: `a < b` becomes
  `(a <=> b) < 0`, `a != b` becomes `!(a == b)`, and `b > a` can use `a < b`
  with the arguments reversed.

### What `a <=> b` returns

It returns an **ordering** (in `<compare>`), not a `bool`. You compare it with 0:

| Type | Values | Used for |
|---|---|---|
| `std::strong_ordering` | `less`, `equal`, `greater` | integers, strings: equal means interchangeable |
| `std::weak_ordering` | `less`, `equivalent`, `greater` | equivalent values may still differ (case-insensitive text) |
| `std::partial_ordering` | also `unordered` | `double`: NaN compares with nothing |

`auto` as the return type of a defaulted `<=>` picks the weakest ordering of
the members.

### Writing `<=>` yourself

When the order isn't "all members in declaration order", return the
ordering of what matters:

```cpp
std::strong_ordering operator<=>(const Score& other) const { return points <=> other.points; }
```

A hand-written `<=>` **does not** declare `==`. Default it
(`bool operator==(const Score&) const = default;`, which compares all
members) or write it yourself, consistent with `<=>`.

## Exercise 5.1: comparison in one line

`Version` has no comparison operators, but the code uses `<`, `==` and `>=`.
Versions compare major first, then minor, then patch: exactly the order of
the members. Add one line to `Version`.

**What you see** (three times):

```
error: invalid operands to binary expression ('Version' and 'Version')
```

<details>
<summary><b>Solution</b></summary>

```cpp
auto operator<=>(const Version&) const = default;
```

That one line provides `<`, `<=`, `>`, `>=`, and through the implicitly
defaulted `==`, also `==` and `!=`. 2.4.1 < 2.10.0 because 4 < 10, compared as
numbers, not as text.

</details>

## Exercise 5.2: ordering by one member

Scores should be ordered by `points` only. The defaulted `<=>` compares
`player` first, so `"Zed"` with 10 points sorts after `"Ana"` with 20.

**What you see:** red `TODO` lines, e.g. `Zed (10) < Ana (20) = "false", expected "true"`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::strong_ordering operator<=>(const Score& other) const { return points <=> other.points; }
```

`Score` now has no `==` at all. Add one if the program needs it, and decide
whether two scores with equal points but different players count as equal.

</details>

## Takeaways

- `auto operator<=>(const T&) const = default;` gives all six comparisons.
- `<=>` returns an ordering; `a < b` is rewritten to `(a <=> b) < 0`.
- A hand-written `<=>` doesn't give you `==`.

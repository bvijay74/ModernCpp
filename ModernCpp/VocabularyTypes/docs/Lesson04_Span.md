# Lesson 4 [C++20]: `std::span`, a view of contiguous elements

> Try the exercises in `lessons/L04_Cpp20_Span.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

A function that processes "some numbers" used to take
`const std::vector<double>&` (and couldn't take an array) or a pointer plus a
size (easy to get wrong). `std::span<T>` (in `<span>`) is a non-owning view of
elements stored next to each other: a pointer and a count, like `string_view`
for any element type.

```cpp
double average(std::span<const double> values);

std::vector<double> v = ...;    average(v);
std::array<double, 3> a = ...;  average(a);
double c[4] = ...;              average(c);
average(std::span(v).first(2)); // part of a container
```

| Member | Returns |
|---|---|
| `s.size()`, `s.empty()` | the number of elements, whether it is 0 |
| `s[i]` | a reference to element `i`; **no bounds check** (C++26 adds `at()`) |
| `s.front()`, `s.back()`, `s.data()` | first / last element, pointer to the first |
| `s.first(n)`, `s.last(n)` | a span of the first / last `n` elements; `n` must not exceed `size()` |
| `s.subspan(offset, n)` | `n` elements starting at `offset` (all the rest if `n` is omitted) |

- `std::span<T>` lets the function **modify** the elements;
  `std::span<const T>` only reads them, and only it accepts a `const`
  container.
- A span can have a fixed size in its type: `std::span<int, 3>`.
- Pass spans by value: they are two words.
- Like every view, a span must not outlive the data. A span into a vector
  dangles when the vector reallocates.

## Exercise 4.1: a read-only parameter

`average()` only reads the values, and is called with a `const` vector of lap
times. Its parameter is a span of modifiable `double`s.

**What you see:**

```
error: no matching function for call to 'average'
```

(The notes explain that a `const std::vector<double>` can't become a
`std::span<double>`.)

<details>
<summary><b>Solution</b></summary>

```cpp
inline double average(std::span<const double> values)
```

</details>

## Exercise 4.2: the last three elements

`sum_of_last_three()` should add up the last three elements, or all of them if
there are fewer than three. It is called with a `std::vector` and with a
`std::array`.

**What you see:** red `TODO` lines, e.g. `sum_of_last_three(vector {10 .. 50}) = 0, expected 120`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::span<const int> tail = values.size() > 3 ? values.last(3) : values;
int sum = 0;
for (int v : tail)
    sum += v;
return sum;
```

`values.last(3)` on a span of two elements would be undefined behaviour,
hence the check.

</details>

## Takeaways

- `std::span<const T>` accepts vectors, arrays and C arrays, and copies none
  of them.
- `first`, `last` and `subspan` make sub-views cheaply.
- Use `span<T>` to modify and `span<const T>` to read.

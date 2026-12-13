# Lesson 6 [C++20]: abbreviated function templates and constrained `auto`

> Try the exercises in `lessons/L06_Cpp20_AbbreviatedTemplates.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### Abbreviated function templates

C++20 allows `auto` as a parameter type of an ordinary function. Each `auto`
parameter becomes its own template parameter:

```cpp
auto twice(auto x) { return x + x; }
// is the same as
template <typename T> auto twice(T x) { return x + x; }

void show(const auto& a, const auto& b);   // two independent types
```

It is still a template: it must be visible where it is called (usually in a
header), and each argument type creates a separate function. Generic lambdas
(C++14) had the same syntax.

### Constrained `auto`

A concept in front of `auto` checks the deduced type, for parameters,
variables and return types:

```cpp
void tick(std::integral auto n);              // only integer types
std::floating_point auto ratio = compute();   // error unless float/double/long double
std::integral auto count() { ... }            // the deduced return type is checked
```

If the deduced type doesn't satisfy the concept, the program doesn't compile,
and the error names the concept. Plain `auto` would silently accept whatever
type comes out. Standard concepts are in `<concepts>`: `std::integral`,
`std::floating_point`, `std::same_as<T>`, `std::convertible_to<T>`, and more.

## Exercise 6.1: a template without the template line

`twice()` takes an `int`, so `twice(1.25)` cuts the value to 1 and returns 2
instead of 2.5. Make it work for any type that supports `+`.

**What you see:** a red `TODO` line `twice(1.25) = 2.000, expected 2.500`.

<details>
<summary><b>Solution</b></summary>

```cpp
inline auto twice(auto x)
```

The return type must be `auto` too: for a `double` argument the result is a
`double`.

</details>

## Exercise 6.2: a type that isn't what the name promises

`games` is declared `std::integral auto`: a whole number of matches. Its
initialiser divides by `90.0` and produces a `double`. Keep the constraint
and fix the expression.

**What you see:**

```
error: deduced type 'double' does not satisfy 'integral'
```

<details>
<summary><b>Solution</b></summary>

```cpp
std::integral auto games = total_minutes / 90;
```

Integer division gives the number of whole matches: 4. With a plain `auto`,
`games` would quietly have been the `double` 4.44.

</details>

## Takeaways

- `auto` parameters make a function a template: one function, many types.
- `concept auto` checks a deduced type and stops the build when it's wrong.

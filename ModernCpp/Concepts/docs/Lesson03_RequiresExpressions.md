# Lesson 3 [C++20]: requires expressions, writing your own concepts

> Try the exercises in `lessons/L03_Cpp20_RequiresExpressions.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

A **requires-expression** describes what a type must support. It is a
`bool` constant: `true` if every requirement in it compiles, `false`
otherwise. Nothing inside is ever executed; it is checked like the operand of
`decltype`.

```cpp
template <typename T>
concept Shape = requires(const T& s, double factor) {  // parameters: imaginary objects
    s.area();                                          // simple requirement
    { s.perimeter() } -> std::convertible_to<double>;  // compound requirement
    typename T::unit_type;                             // type requirement
    requires sizeof(T) <= 64;                          // nested requirement
};
```

| Requirement | Form | True when |
|---|---|---|
| simple | `expr;` | the expression compiles |
| compound | `{ expr } -> concept<args>;` | it compiles **and** `concept<decltype((expr)), args>` holds |
| compound, `noexcept` | `{ expr } noexcept;` | it compiles and can't throw |
| type | `typename T::name;` | the type exists |
| nested | `requires bool-expr;` | the constant expression is `true` |

- After `->` comes a **concept**, not a type. `-> double` was the syntax of the
  experimental Concepts TS and isn't valid C++20. For "exactly double", write
  `-> std::same_as<double>`.
- A simple requirement only checks that the expression compiles:
  `s.area();` is satisfied even if `area()` returns a string. To check the
  result's type, use a compound requirement.
- A requires-expression can also be used on its own, outside a concept:
  `if constexpr (requires { x.size(); }) ...`.

## Exercise 3.1: `-> type` isn't C++20

`HasPerimeter` requires `{ s.perimeter() } -> double;`, which compilers reject.

**What you see:**

```
error: expected concept name with optional arguments          (Clang)
error: return-type-requirement is not a type-constraint       (GCC)
```

<details>
<summary><b>Solution</b></summary>

```cpp
{ s.perimeter() } -> std::convertible_to<double>;
```

</details>

## Exercise 3.2: `HasArea`

`HasArea<T>` should be true when `s.area()` compiles for a `const T` and gives
something convertible to `double`. `Label` has an `area()` that returns a
`std::string`; it must not count.

**What you see:** red `TODO` lines, e.g. `HasArea<int> = "true", expected "false"`.

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
concept HasArea = requires(const T& s) {
    { s.area() } -> std::convertible_to<double>;
};
```

With the simple requirement `s.area();`, `Label` would pass.

</details>

## Exercise 3.3: `Container`

`Container<T>` should require a nested type `value_type`, and that `c.size()`
and `c.begin()` compile for a `const T& c`.

**What you see:** red `TODO` lines, e.g. `Container<Circle> = "true", expected "false"`.

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
concept Container = requires(const T& c) {
    typename T::value_type;
    c.size();
    c.begin();
};
```

The standard library has stricter versions of this: `std::ranges::range` and
`std::ranges::sized_range`.

</details>

## Takeaways

- `requires(params) { requirements }` is `true` when every requirement
  compiles.
- Use compound requirements, `{ e } -> concept;`, to check what an expression
  returns.
- After `->` goes a concept (`std::convertible_to<double>`), never a plain
  type.

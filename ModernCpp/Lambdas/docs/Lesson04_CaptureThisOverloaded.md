# Lesson 4 [C++17]: capturing `*this`, and the "overloaded" pattern

> Try the exercises in `lessons/L04_Cpp17_CaptureThisOverloaded.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### `[this]` vs `[*this]`

In a member function, `[this]` captures the **pointer**. The lambda reads the
members as they are when it *runs*. If the object is destroyed before that,
the pointer dangles. This is a classic bug with callbacks and threads.

C++17 `[*this]` captures a **copy of the object**: a snapshot that the
lambda owns.

| Capture | Reads | Safe after the object is gone? |
|---|---|---|
| `[this]` | the current values | no |
| `[*this]` (C++17) | the values when the lambda was created | yes |

(C++20 deprecates the implicit capture of `this` through `[=]`; write
`[=, this]` or `[=, *this]`.)

### The "overloaded" pattern

A struct can inherit from several lambdas and make all their `operator()`s
visible, giving one callable with several overloads:

```cpp
template <class... Ts> struct overloaded : Ts... { using Ts::operator()...; };
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;   // not needed in C++20
```

`std::visit` calls the lambda that matches the type currently stored in the
variant, and **returns that lambda's result**. All the lambdas must
therefore return the same type: here every one returns `std::string`. If one
returned `std::string` and another a string literal (`const char*`), the
`std::visit` call wouldn't compile. A type in the variant with no matching
lambda (and no conversion to one) is a compile error too.

This relies on three C++17 features: pack expansion in a `using`
declaration, aggregate initialisation of base classes, and class template
argument deduction (the guide). It is the usual way to write a visitor for
`std::variant`:

```cpp
std::visit(overloaded{
    [](int i) { ... },
    [](const std::string& s) { ... },
}, value);
```

## Exercise 4.1: a snapshot of the score

`snapshot()` returns a function that should report the score at the moment of
the snapshot. The current lambda reads the score when it is called, so it also
sees later points.

**What you see:** a red `TODO` line `snapshot taken at 15, read after two more points = 45, expected 15`.

<details>
<summary><b>Solution</b></summary>

```cpp
return [*this] { return points_; };
```

</details>

## Exercise 4.2: the missing overload

`describe()` visits a `std::variant<int, double, std::string>` with an
`overloaded` set of lambdas. There is no lambda for `double`, so a double is
reported as "int".

**What you see:** a red `TODO` line `describe(0.5) = "int", expected "double"`.

**Why:** without an overload for `double`, overload resolution converts the
`double` to `int` and calls the `int` lambda. It's a silent conversion, and an
easy bug to miss.

<details>
<summary><b>Solution</b></summary>

```cpp
[](double) { return std::string("double"); },
```

</details>

## Takeaways

- `[this]` captures a pointer; `[*this]` (C++17) captures a copy.
- `overloaded{...}` merges lambdas into one overload set, ideal for
  `std::visit`.

# Lesson 1 [C++11]: before concepts, SFINAE and `std::enable_if`

> Try the exercises in `lessons/L01_Cpp11_Sfinae.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Templates often should accept only *some* types: integers only, anything with
a `size()`, anything you can add. C++20 has concepts for that (lessons 2–5).
Before C++20 the tool was **SFINAE**: *Substitution Failure Is Not An Error*.

When the compiler considers a function template for a call, it deduces the
template arguments and **substitutes** them into the declaration: the return
type, the parameter types, the template parameters. If that produces an
invalid type or expression, the template is quietly **removed from the
candidates**. It's not an error, as long as another candidate is left.
An error inside the function's *body* is not covered: it is always a hard
error.

### `std::enable_if`

`std::enable_if<Condition, T>` (in `<type_traits>`) has a member `type` (equal
to `T`, `void` by default) **only when the condition is true**. Using
`::type` in a declaration therefore switches the template on or off:

```cpp
template <typename T,
          typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
std::string describe(T);
```

C++14 shortens it to `std::enable_if_t<cond, int> = 0`, and C++17 the trait to
`std::is_integral_v<T>`.

**The classic mistake** is putting the condition in a *default template
argument*: `typename = std::enable_if_t<cond>`. Default arguments are not part
of a template's signature, so two such overloads that differ only in the
condition are the same template declared twice.

### Detecting whether an expression compiles

The same mechanism answers "does `t.size()` compile?". Two overloads: one is
viable only if the expression is valid; the other (taking `...`, the worst
possible match) is always viable:

```cpp
template <typename T> std::false_type has_size_test(...);
template <typename T> auto has_size_test(int) -> decltype(std::declval<const T&>().size(), std::true_type{});
template <typename T> struct has_size : decltype(has_size_test<T>(0)) {};
```

- `std::declval<const T&>()` (in `<utility>`) is an imaginary `const T&` that
  may only be used in unevaluated contexts like `decltype`.
- `decltype(a, b)` uses the comma operator: `a` must compile, and the type is
  that of `b`.
- The call `has_size_test<T>(0)` prefers `(int)` over `(...)` whenever the
  `(int)` version survives substitution.

It works, but the code hides its intent, and when no overload is left the
error message lists every candidate and why it was removed. That is why
C++20 introduced concepts.

## Exercise 1.1: two overloads that are one

`describe()` has an overload for integers and one for floating-point types,
each switched on by `enable_if` in a default template argument. The compiler
sees the same template twice.

**What you see:**

```
error: template parameter redefines default argument
error: redefinition of 'describe'
```

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T, typename std::enable_if<std::is_integral<T>::value, int>::type = 0>
std::string describe(T)
...
template <typename T, typename std::enable_if<std::is_floating_point<T>::value, int>::type = 0>
std::string describe(T)
```

Now the condition is part of the template parameter's *type*. The two
templates differ, and for each call one of them fails substitution.

</details>

## Exercise 1.2: detecting `size()`

`has_size<T>::value` should be `true` when `t.size()` compiles for a
`const T`. The always-viable fallback is there; the overload that detects the
expression is missing, so the answer is always `false`.

**What you see:** red `TODO` lines, e.g. `has_size<std::string> = "false", expected "true"`.

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
auto has_size_test(int) -> decltype(std::declval<const T&>().size(), std::true_type{});
```

For `int`, `std::declval<const int&>().size()` is invalid, so this overload
fails substitution and the `(...)` fallback answers `false_type`. C++17 has
`std::void_t` for a shorter version; in C++20 it is just
`requires(const T& t) { t.size(); }` (lesson 3).

</details>

## Takeaways

- SFINAE: an invalid type or expression in a template's *declaration* removes
  it from overload resolution; in the body it is an error.
- Put `enable_if` in a template parameter's type (`..., int>::type = 0`), not
  in a default argument.
- Detection idiom: an overload that is viable only if an expression compiles,
  and a `...` fallback.

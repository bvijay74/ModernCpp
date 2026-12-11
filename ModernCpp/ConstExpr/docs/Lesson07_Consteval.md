# Lesson 7 [C++20]: `consteval`

> Try the exercises in `lessons/L07_Cpp20_Consteval.h` first.
> This page explains the concept, then gives the solutions.

## The concept

| | may run at compile time | may run at runtime |
|---|---|---|
| `constexpr` function | yes | yes |
| `consteval` function ("immediate function") | yes, **must** | no |

Every call of a `consteval` function must be a constant expression. The result
can still be stored in an ordinary variable: `int v = cube(3);` is fine,
because `cube(3)` itself is computed by the compiler.

The main use is **checking values at compile time**. If a `consteval` function
reaches a `throw` (or anything else not allowed in a constant expression)
while the compiler runs it, the build fails. Bad input can never reach the
running program. C++20's `std::format` uses this to check format strings.

## Exercise 7.1: a runtime argument

**What you see:**

```
error: call to consteval function 'l07::cube' is not a constant expression
note: read of non-const variable 'side' is not allowed in a constant expression
```

**Solution:** make the argument a constant.

```cpp
constexpr int side = 3;
```

## Exercise 7.2: a `constexpr` function calling a `consteval` one

**What you see:**

```
error: call to consteval function 'l07::cube' is not a constant expression
note: function parameter 'x' with unknown value cannot be used in a constant expression
```

**Why:** a `constexpr` function may run at runtime, so the compiler can't
assume its parameter `x` is a constant. Calling `cube(x)` inside it isn't
allowed.

**Solution:** make the caller `consteval` too.

```cpp
consteval int cube_plus_one(int x) { return cube(x) + 1; }
```

C++23 (P2564, "consteval needs to propagate up") does this automatically, but
only for function templates and lambdas. A plain `constexpr` function like this
one still has to be marked `consteval` by hand.

## Exercise 7.3: rejecting bad values at compile time

**What you see:** red `TODO` lines such as
`checked_percent(150) rejected? = "no", expected "yes"`.

**Solution:**

```cpp
consteval int checked_percent(int p)
{
    if (p < 0 || p > 100)
        throw "percent out of range";
    return p;
}
```

A `throw` is allowed in the body. It just must never be **reached** during
constant evaluation. If it is, the build fails. Try it:
`constexpr int bad = checked_percent(150);` fails to build, with a note
pointing at the `throw`.

How does the lesson test this without breaking the build? The `accepted<P>`
concept asks the compiler whether `checked_percent(P)` *would* be a constant
expression, and answers `true` or `false` instead of failing the build.
Clang and GCC 13+ handle this. Older GCC versions and MSVC report the bad value
as a hard error even there, so on those compilers the lesson asks you to do
the `constexpr int bad = ...` test yourself.

## Takeaways

- `consteval` = must run at compile time; `constexpr` = may.
- Parameters of a `constexpr` function are not constants. They can't be passed
  to a `consteval` function.
- A `throw` inside a `consteval` function turns invalid input into a compile
  error.

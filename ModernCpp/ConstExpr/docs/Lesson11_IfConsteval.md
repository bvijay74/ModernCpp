# Lesson 11 [C++23]: `if consteval`

> Try the exercises in `lessons/L11_Cpp23_IfConsteval.h` first.
> This page explains the concept, then gives the solutions.

## The concept

```cpp
if consteval { /* compile time */ } else { /* runtime */ }
if !consteval { /* runtime */ }
```

It replaces `if (std::is_constant_evaluated())` from lesson 9 and fixes two
problems with it:

1. **Calling `consteval` functions.** In the `if consteval` branch you may
   call a `consteval` function with the function's own parameters. With
   `is_constant_evaluated()` the branch is ordinary code that might run at
   runtime, so that call is an error.
2. **No `if constexpr` trap.** There is no condition to misuse. The braces are
   required.

The lesson checks `__cpp_if_consteval` and shows "Not available" on compilers
without it. Clang 14+ and GCC 12+ support it; with MSVC, set the language
standard to "Preview - Features from the Latest C++ Working Draft".

## Exercise 11.1: `is_constant_evaluated()` + `consteval` call

**What you see:**

```
error: call to consteval function 'l11::checked_square' is not a constant expression
note: function parameter 'x' with unknown value cannot be used in a constant expression
```

**Solution:**

```cpp
constexpr int square(int x)
{
    if consteval {
        return checked_square(x);
    }
    return x * x;
}
```

## Exercise 11.2: which path, C++23 style

**What you see:** red `TODO` lines, e.g.
`constexpr auto w = where() = "?", expected "compile time"`.

**Solution:**

```cpp
constexpr const char* where()
{
    if consteval {
        return "compile time";
    } else {
        return "runtime";
    }
}
```

## Takeaways

- Prefer `if consteval` over `std::is_constant_evaluated()` in C++23.
- Inside `if consteval { }` the code is an immediate context: `consteval`
  functions may be called with the function's parameters.

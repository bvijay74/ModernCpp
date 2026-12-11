# Lesson 12 [C++23]: `static constexpr` locals and `constexpr std::unique_ptr`

> Try the exercises in `lessons/L12_Cpp23_RelaxedRules.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

C++23 removes more `constexpr` restrictions:

| Feature | Paper | Feature-test macro |
|---|---|---|
| `static constexpr` local variables in a `constexpr` function | P2647 | `__cpp_constexpr >= 202211L` |
| `std::unique_ptr` usable in constant expressions | P2273 | `__cpp_lib_constexpr_memory >= 202202L` |
| non-literal variables, `goto` and labels allowed in code that is never evaluated at compile time | P2242 | `__cpp_constexpr >= 202110L` |
| a `constexpr` function no longer needs to be callable in a constant expression at all | P2448 | `__cpp_constexpr >= 202207L` |

`static constexpr` locals let a lookup table live inside the function that
uses it. Before C++23 it had to be at namespace scope or a `static` class
member.

The lesson checks the macros and shows "Not available" on compilers without
them. Support is recent: GCC 13+ has both features; Clang 16+ has the language
part and gets `constexpr unique_ptr` from libc++ 16+ or libstdc++ 13+. On MSVC,
use the latest toolset with the Preview standard and let the lesson tell you.

## Exercise 12.1: a table inside the function

Return the number of days in a month from a lookup table that lives inside the
function. C++23 allows `static constexpr` variables in `constexpr` functions.

**What you see:** red `TODO` lines, e.g. `days_in_month(2) = 0, expected 28`.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int days_in_month(int m)
{
    static constexpr int kDays[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    return kDays[m - 1];
}
```

Before C++23 the `static` line is an error (GCC: `'kDays' defined 'static' in
'constexpr' function only available with '-std=c++2b'`). Clang accepts it with a
warning, as an extension.

</details>

## Exercise 12.2: `std::unique_ptr` at compile time

`box` holds 41 in a `std::unique_ptr` that is created at compile time. Add 1
to the value it owns.

**What you see:** a red `TODO` line `boxed_answer() = 41, expected 42`.

<details>
<summary><b>Solution</b></summary>

```cpp
*box += 1;
```

`make_unique` allocates, and the `unique_ptr` destructor frees the memory when
`boxed_answer()` returns. That follows the transient-allocation rule from
lesson 10.

</details>

## Takeaways

- C++23 lets lookup tables be `static constexpr` locals.
- `std::unique_ptr` works in constant expressions, freeing its memory
  automatically.
- Check feature-test macros when a feature is new: support differs between
  compilers.

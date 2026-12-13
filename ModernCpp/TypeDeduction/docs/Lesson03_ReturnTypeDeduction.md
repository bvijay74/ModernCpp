# Lesson 3 [C++14]: return type deduction and `decltype(auto)`

> Try the exercises in `lessons/L03_Cpp14_ReturnTypeDeduction.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

C++14 deduces a function's return type from its `return` statements:

```cpp
auto square(int x) { return x * x; }       // returns int
auto make_list() { return std::vector<int>{1, 2}; }
```

The rules:

- **Every `return` must deduce the same type.** `return 0;` (int) and
  `return 0.5;` (double) in one function is an error; there is no common type.
- A function with `auto` return type must be defined before it is called in a
  way that needs the type (its body is needed to deduce it).
- It may be recursive, as long as a non-recursive `return` comes first.
- **`auto` never returns a reference**: it decays like an `auto` variable.
  `auto get(std::vector<int>& v) { return v[0]; }` returns an `int` copy.

### `decltype(auto)`

`decltype(auto)` deduces with the `decltype` rules instead (lesson 2), so it
keeps references:

| Return statement | `auto` returns | `decltype(auto)` returns |
|---|---|---|
| `return v[i];` (an lvalue `int&`) | `int` (copy) | `int&` |
| `return x;` (a local `int`) | `int` | `int` |
| `return (x);` (a local in parentheses) | `int` | `int&`: **a dangling reference to a local!** |

`decltype(auto)` is meant for forwarding functions that return exactly what
they call. For your own functions, `auto&` or `const auto&` says "returns a
reference" more plainly.

## Exercise 3.1: returning the element itself

`element(v, i)` should give access to the element, so that
`element(v, 0) = 7` changes the vector. The function returns `auto`.

**What you see:**

```
error: expression is not assignable
```

**Why:** `auto` makes the function return an `int` copy, a temporary. You
can't assign to a temporary.

<details>
<summary><b>Solution</b></summary>

```cpp
inline decltype(auto) element(std::vector<int>& v, std::size_t i)
```

`auto&` works here too.

</details>

## Exercise 3.2: two returns, two types

`average()` returns `0` for an empty vector and `sum / v.size()` otherwise.
The two `return` statements disagree about the type.

**What you see:**

```
error: 'auto' in return type deduced as 'double' here but deduced as 'int' in earlier return statement
```

<details>
<summary><b>Solution</b></summary>

```cpp
if (v.empty())
    return 0.0;
```

Or declare the return type: `inline double average(...)`.

</details>

## Takeaways

- `auto` return types are deduced from the `return`s, and all of them must
  agree.
- `auto` returns a value; `decltype(auto)` (or `auto&`) can return a
  reference.
- Never `return (local);` from a `decltype(auto)` function.

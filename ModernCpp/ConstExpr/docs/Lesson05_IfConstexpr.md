# Lesson 5 [C++17]: `if constexpr`

> Try the exercises in `lessons/L05_Cpp17_IfConstexpr.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

```cpp
if constexpr (condition) { A } else { B }
```

- The condition must be a compile-time constant.
- The compiler chooses the branch while compiling.
- Inside a **template**, the branch not taken is **discarded**: it is not
  compiled for that type. So it may contain code that would not compile for
  that type.

An ordinary `if` compiles both branches for every type, even though only one
of them can run.

Before C++17 the same effect needed tag dispatch or `std::enable_if` overloads.
`if constexpr` keeps it in one function.

Note: the discarding only happens inside templates. In ordinary code both
branches are still checked.

## Exercise 5.1: an ordinary `if` on a type

`value_of()` should follow a pointer, and return a plain value as it is. With
an ordinary `if`, both branches are compiled for every type, and one of them
can't compile for `int`.

**What you see** (for `value_of(n)` with an `int`):

```
error: indirection requires pointer operand ('int' invalid)
error: cannot initialize return object of type 'int' with an rvalue of type 'int *'
```

**Why:** with a plain `if`, `value_of<int>` contains `*v`, and `value_of<int*>`
contains `return v;` (an `int*` returned as `int`). Both branches are compiled
for both types, even though the condition picks the right one at runtime.

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
int value_of(T v)
{
    if constexpr (std::is_pointer_v<T>)
        return *v;
    else
        return v;
}
```

</details>

## Exercise 5.2: choosing by type

`kind_of<T>()` should name the category of `T`: integer, floating point or
other. Choose the result with `if constexpr` and the type traits named in the
code.

**What you see:** red `TODO` lines, e.g. `kind_of<int>() = "?", expected "integer"`.

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
constexpr const char* kind_of()
{
    if constexpr (std::is_integral_v<T>)
        return "integer";
    else if constexpr (std::is_floating_point_v<T>)
        return "floating point";
    else
        return "other";
}
```

</details>

## Takeaways

- `if constexpr` chooses a branch at compile time.
- In a template, the branch not taken isn't compiled, so it may use operations
  the type doesn't support.
- It replaces tag dispatch and many `enable_if` overload sets.

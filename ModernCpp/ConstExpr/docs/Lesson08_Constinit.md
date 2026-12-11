# Lesson 8 [C++20]: `constinit`

> Try the exercises in `lessons/L08_Cpp20_Constinit.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

| | initialised at compile time | can change at runtime |
|---|---|---|
| `constexpr int a = 1;` | yes | no (it is `const`) |
| `constinit int b = 1;` | yes, guaranteed | **yes** |
| `int c = f();` (global) | maybe | yes |

`constinit` only applies to variables with static or thread storage duration:
globals, namespace-scope variables, `static` members and `static` locals.

**Why it exists: the static initialisation order fiasco.** When a global's
start value has to be computed at runtime, it is set up before `main` in an
unspecified order across `.cpp` files. If one global's initialiser reads
another global that isn't set up yet, the program reads garbage or zero.
`constinit` makes the compiler guarantee the value is baked into the program
(constant initialisation). It refuses to build otherwise.

`constinit` is not `const`. Combine them to get `constexpr`-like behaviour for
an `extern` variable declared in a header: `extern const int x;` plus
`constinit const int x = 42;` in a `.cpp`.

## Exercise 8.1: a constant that must change

`visits` must hold 0 before the program starts and then count up while it
runs. Its current declaration doesn't allow it to change.

**What you see:**

```
error: cannot assign to variable 'visits' with const-qualified type 'const int'
```

(The same error also appears in `run()`, where the lesson resets the counter.)

**Why:** `constexpr` implies `const`.

<details>
<summary><b>Solution</b></summary>

```cpp
constinit int visits = 0;
```

</details>

## Exercise 8.2: an initialiser that isn't constant

`limit` is `constinit`, so its initial value must be computed at compile time.
The function that computes it could run at compile time but isn't allowed to:
fix the function.

**What you see:**

```
error: variable does not have a constant initializer
note: required by 'constinit' specifier here
note: non-constexpr function 'default_limit' cannot be used in a constant expression
```

**Why:** `constinit` demands a compile-time initialiser, and `default_limit()`
can't run at compile time.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int default_limit() { return 10 * 10; }
```

Without `constinit`, `int limit = default_limit();` would compile silently and
run at startup. `constinit` turns that hidden runtime initialisation into an
error you can see.

</details>

## Takeaways

- `constinit` = start value fixed at compile time, variable stays mutable.
- Use it on globals to rule out the static initialisation order fiasco.
- `constexpr` variable = `constinit` + `const` (and usable in constant
  expressions).

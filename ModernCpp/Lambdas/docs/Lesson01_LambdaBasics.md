# Lesson 1 [C++11]: lambda expressions and captures

> Try the exercises in `lessons/L01_Cpp11_LambdaBasics.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

A lambda expression is a function written right where it is needed, usually
as an argument to an algorithm:

```cpp
[captures](parameters) -> return_type { body }

auto is_even = [](int x) { return x % 2 == 0; };
int evens = std::count_if(v.begin(), v.end(), is_even);
```

The return type is deduced from the `return` statements, so `-> type` is only
needed when it is ambiguous.

### Captures

The body can only use the local variables you **capture**:

| Capture | Meaning |
|---|---|
| `[]` | nothing |
| `[x]` | a copy of `x`, taken when the lambda is created; read-only |
| `[&x]` | a reference to `x`; sees and changes the real variable |
| `[x, &y]` | mixed |
| `[=]`, `[&]` | everything the body uses, by copy / by reference |
| `[this]` | the members of the object (in a member function) |

Global variables and `static` locals need no capture.

The algorithms in this lesson: `std::count_if(first, last, pred)` returns how
many elements make `pred` return `true`; `std::sort(first, last, comp)`
returns nothing and reorders the range so that `comp(a, b)` is `true`
whenever `a` comes before `b`. Prefer explicit
captures over `[=]`/`[&]`: the dependencies are visible, and you can't
accidentally capture something large or short-lived.

## Exercise 1.1: a variable that wasn't captured

`std::count_if` counts the values above `limit`, using a lambda. The lambda's
body uses `limit`, which it can't see.

**What you see:**

```
error: variable 'limit' cannot be implicitly captured in a lambda with no capture-default specified
```

<details>
<summary><b>Solution</b></summary>

```cpp
[limit](int x) { return x > limit; }
```

</details>

## Exercise 1.2: changing a captured variable

`tick()` should increase the variable `count` each time it is called: after
three calls `count` must be 3. The lambda's capture doesn't allow that.

**What you see:**

```
error: cannot assign to a variable captured by copy in a non-mutable lambda
```

**Why:** `[count]` captures a copy, and a lambda's copies are read-only by
default. Even with `mutable` (lesson 2) the lambda would change its own copy,
not `count`.

<details>
<summary><b>Solution</b></summary>

```cpp
auto tick = [&count]() { ++count; };
```

</details>

## Exercise 1.3: a comparison for `std::sort`

Sort the scores from highest to lowest by passing a lambda as the comparison
to `std::sort`.

**What you see:** red `TODO` lines, e.g. `scores[0] = 0, expected 40`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::sort(scores.begin(), scores.end(), [](int a, int b) { return a > b; });
```

The comparison answers "should `a` come before `b`?". It must be a strict
ordering: use `>` or `<`, never `>=` (that breaks `std::sort`).

</details>

## Takeaways

- Lambdas put the behaviour next to the call that uses it.
- Captures decide what the body may use: by copy (`[x]`) or by reference
  (`[&x]`).
- Copies are read-only; capture by reference to change the original.

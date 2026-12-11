# Lesson 5 [C++17]: `shared_ptr` to arrays

> Try the exercises in `lessons/L05_Cpp17_SharedArrays.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Before C++17, `std::shared_ptr<int> p(new int[3]);` compiled but was a bug: the
default deleter calls `delete`, not `delete[]` (undefined behaviour). There
was also no `operator[]`. The workaround was a custom deleter
(`std::default_delete<int[]>()`).

| Standard | What you can write |
|---|---|
| C++17 | `std::shared_ptr<int[]> p(new int[3]);`: calls `delete[]`, has `p[i]` |
| C++20 | `auto q = std::make_shared<int[]>(3);`: one allocation, elements zeroed |
| C++20 | `auto r = std::make_shared<double[]>(n, 0.5);`: every element 0.5 |

Arrays of fixed size work too: `std::make_shared<int[4]>()`.

`make_shared<T[]>(n)` value-initialises the elements (0 for numbers). When you
will overwrite every element anyway, C++20's
`std::make_shared_for_overwrite<T[]>(n)` skips that step. A shared array
doesn't remember its length: keep `n` yourself.

Use a shared array when several owners need the same block of raw memory, e.g.
a buffer shared between threads or with a C API. Otherwise
`std::vector<T>`, or `std::shared_ptr<std::vector<T>>` if it really must be
shared, is simpler.

## Exercise 5.1: the wrong type for an array

`scores` owns an array of three ints, but its type is for a single `int`. The
compile error is about `operator[]`; the wrong type also hides a second bug.

**What you see:**

```
error: type 'std::shared_ptr<int>' does not provide a subscript operator
```

<details>
<summary><b>Solution</b></summary>

```cpp
std::shared_ptr<int[]> scores(new int[3]{15, 30, 40});
```

The fix also corrects the hidden bug: the array is now released with
`delete[]`.

</details>

## Exercise 5.2: `make_shared` for arrays (C++20)

Return a shared array of n doubles, all 0.5, with one call to
`std::make_shared`. This exercise needs C++20.

**What you see:** a red `TODO` line `make_levels(4) = "nullptr", expected "an array"`.
With C++17 the exercise prints "Not available".

<details>
<summary><b>Solution</b></summary>

```cpp
return std::make_shared<double[]>(n, 0.5);
```

</details>

## Takeaways

- `shared_ptr<T[]>` (C++17) is the correct way to share an array: `delete[]`
  and `operator[]`.
- C++20 adds `make_shared<T[]>(n)` and `make_shared<T[]>(n, value)`.

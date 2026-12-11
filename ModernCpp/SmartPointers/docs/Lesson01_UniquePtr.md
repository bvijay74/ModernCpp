# Lesson 1 [C++11]: `std::unique_ptr`, one owner

> Try the exercises in `lessons/L01_Cpp11_UniquePtr.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Memory from `new` must be released with `delete` exactly once, on every path
out of a function, including when an exception is thrown. Forget it and you
leak; do it twice and the program may crash.

`std::unique_ptr<T>` (in `<memory>`) **owns** an object and deletes it
automatically when the `unique_ptr` itself goes away. It is as small and as
fast as a raw pointer.

```cpp
std::unique_ptr<int> p(new int(5));     // C++11
auto q = std::make_unique<int>(5);      // C++14: preferred, no naked new
*p = 6;                                 // use it like a pointer
p.reset();                              // delete the object now; p is empty
p.reset(new int(7));                    // delete the old object (if any), own the new one
if (!p) { ... }                         // empty test: a unique_ptr converts to bool
int* raw = q.get();                     // the raw pointer (nullptr if empty); q still owns it
int* mine = q.release();                // q gives up ownership, returns the pointer, is empty
delete mine;                            // ... so now you must delete it yourself
```

- **One owner.** A `unique_ptr` can't be copied, only moved (see the
  MoveSemantics tutorial).
- **Arrays:** `std::unique_ptr<T[]>` calls `delete[]` and has `operator[]`.
  `std::make_unique<T[]>(n)` (C++14) creates n value-initialised elements.
  Most of the time `std::vector<T>` is the better choice.
- `release()` gives up ownership *without* deleting, and returns the raw
  pointer. You are then responsible for deleting it, so it is rarely what you
  want.

## Exercise 1.1: initialising from a raw pointer

`score` should own an `int` created with `new`. The form of initialisation
used isn't allowed for a `unique_ptr`. Keep `new int(42)`.

**What you see:**

```
error: no viable conversion from 'int *' to 'std::unique_ptr<int>'
```

**Why:** the constructor that takes a raw pointer is `explicit`. Writing
`= new int(42)` asks for an implicit conversion, which is refused, so ownership
of a raw pointer is never taken by accident.

<details>
<summary><b>Solution</b></summary>

```cpp
std::unique_ptr<int> score(new int(42));
```

Better from C++14: `auto score = std::make_unique<int>(42);`.

</details>

## Exercise 1.2: destroying the object early

`discard()` must destroy the object `p` owns immediately and leave `p` empty.
The test counts the living objects before and after.

**What you see:** red `TODO` lines, e.g. `objects still alive after discard(p) = 1, expected 0`.

<details>
<summary><b>Solution</b></summary>

```cpp
p.reset();
```

`p = nullptr;` does the same.

</details>

## Exercise 1.3: owning an array

`make_squares(n)` returns an owned array of n ints holding 0, 1, 4, 9, … The
test checks the first and the last element.

**What you see:** a red `TODO` line `make_squares(5) = "nullptr", expected "an array"`.

<details>
<summary><b>Solution</b></summary>

```cpp
inline std::unique_ptr<int[]> make_squares(int n)
{
    std::unique_ptr<int[]> a(new int[n]);
    for (int i = 0; i < n; ++i)
        a[i] = i * i;
    return a;
}
```

From C++14, `auto a = std::make_unique<int[]>(n);`. Returning `a` moves it out
of the function; no `std::move` needed.

</details>

## Takeaways

- `unique_ptr` = exactly one owner, automatic `delete`, zero overhead.
- Its raw-pointer constructor is `explicit`; prefer `std::make_unique` (C++14).
- `reset()` deletes now; `get()` peeks without owning.
- `unique_ptr<T[]>` for arrays, but consider `std::vector` first.

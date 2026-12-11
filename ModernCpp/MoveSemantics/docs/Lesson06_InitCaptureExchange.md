# Lesson 6 [C++14]: init-capture and `std::exchange`

> Try the exercises in `lessons/L06_Cpp14_InitCaptureExchange.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### Init-capture (generalised lambda capture)

C++11 lambdas capture by copy `[x]` or by reference `[&x]`. A move-only object
could be neither copied in, nor safely referenced if the lambda outlives it.
C++14 lets a capture declare a new member with any initialiser:

```cpp
auto task = [data = std::move(data)] { use(data); };
auto f    = [total = a + b] { return total; };
```

### `std::exchange`

`std::exchange(obj, new_value)` assigns `new_value` to `obj` and returns the
old value. It is exactly "take the value and reset the source", the core of
every move constructor:

```cpp
Handle(Handle&& other) noexcept : id_(std::exchange(other.id_, -1)) {}
```

C++14 also added `std::make_unique`, the safe way to create a `unique_ptr`.

## Exercise 6.1: moving a `unique_ptr` into a lambda

The lambda should own the `unique_ptr` `score`. A `unique_ptr` can't be
captured by copy: change the capture list.

**What you see:**

```
error: call to deleted constructor of 'std::unique_ptr<int>'
```

**Why:** `[score]` captures by copy, and `unique_ptr` can't be copied.

<details>
<summary><b>Solution</b></summary>

```cpp
auto announce = [score = std::move(score)] { return *score; };
```

The lambda's member `score` now owns the int; the outer `score` is empty.

</details>

## Exercise 6.2: a move constructor with `std::exchange`

`Handle`'s move constructor takes the id but leaves it in the source too, so
two objects would think they own it. The source must be left holding -1.

**What you see:** a red `TODO` line `a.id() after the move = 3, expected -1`.

**Why it matters:** if both objects kept id 3, both destructors would close the
same file or window.

<details>
<summary><b>Solution</b></summary>

```cpp
Handle(Handle&& other) noexcept : id_(std::exchange(other.id_, -1)) {}
```

</details>

## Takeaways

- `[name = expr]` captures anything, including by move.
- `std::exchange` takes a value and resets the source in one expression.

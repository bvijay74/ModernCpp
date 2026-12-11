# Lesson 6 [C++14]: init-capture and `std::exchange`

> Try the exercises in `lessons/L06_Cpp14_InitCaptureExchange.h` first.
> This page explains the concept, then gives the solutions.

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

**What you see:**

```
error: call to deleted constructor of 'std::unique_ptr<int>'
```

**Why:** `[score]` captures by copy, and `unique_ptr` can't be copied.

**Solution:**

```cpp
auto announce = [score = std::move(score)] { return *score; };
```

The lambda's member `score` now owns the int; the outer `score` is empty.

## Exercise 6.2: a move constructor with `std::exchange`

**What you see:** a red `TODO` line `a.id() after the move = 3, expected -1`.

**Why it matters:** if both objects kept id 3, both destructors would close the
same file or window.

**Solution:**

```cpp
Handle(Handle&& other) noexcept : id_(std::exchange(other.id_, -1)) {}
```

## Takeaways

- `[name = expr]` captures anything, including by move.
- `std::exchange` takes a value and resets the source in one expression.

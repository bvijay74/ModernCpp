# Lesson 4 [C++11]: `noexcept` moves, `std::vector` growth and `emplace_back`

> Try the exercises in `lessons/L04_Cpp11_NoexceptAndVector.h` first.
> This page explains the concept, then gives the solutions.

## The concept

### Why `noexcept` changes what `std::vector` does

When a vector is full, `push_back` allocates a bigger block and transfers the
elements. If a **move** threw halfway, some elements would be in the new block
and some moved-from in the old one: the vector couldn't be restored. A
**copy** that throws leaves the old block untouched. To keep this "strong
exception guarantee", the vector uses `std::move_if_noexcept`:

| Move constructor | What the vector does when it grows |
|---|---|
| `noexcept` | moves |
| may throw, and the type is copyable | **copies** |
| may throw, and the type is move-only | moves (no choice) |

So: mark move constructors and move assignments `noexcept`. Generated and
`= default` ones are `noexcept` automatically when all members' moves are.

### `push_back` vs `emplace_back`

```cpp
v.push_back(Tracked("do"));   // builds a temporary, then moves it in
v.emplace_back("do");         // builds the element in place from "do"
```

`emplace_back` forwards its arguments to the element's constructor (lesson 5
shows how).

`reserve(n)` avoids growth altogether when you know the size.

## Exercise 4.1: a move constructor without `noexcept`

**What you see:** a red `TODO` line `copies while the vector grew = 7, expected 0`
(with libstdc++; the number depends on how the library grows the vector).

**Solution:**

```cpp
Note(Note&& other) noexcept : sound_(std::move(other.sound_)) {}
```

Or simply `Note(Note&&) noexcept = default;`.

## Exercise 4.2: building elements in place

**What you see:** red `TODO` lines, e.g. `moves while filling = 3, expected 0`.

**Solution:**

```cpp
v.emplace_back("do");
v.emplace_back("re");
v.emplace_back("mi");
```

## Takeaways

- Make move operations `noexcept`, or `std::vector` will copy on growth.
- `emplace_back(args...)` constructs in place; `push_back(T(...))` adds a move.
- `reserve()` when you know the final size.

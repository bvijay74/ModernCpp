# Lesson 9 [C++23]: `std::move_only_function` and deducing `this`

> Try the exercises in `lessons/L09_Cpp23_MoveOnlyFunction.h` first.
> This page explains the concept, then gives the solutions.

## The concept

### `std::move_only_function`

`std::function` can be copied, so everything stored in it must be copyable.
A lambda that owns a `unique_ptr` is move-only and can't be stored. C++23 adds
`std::move_only_function` (in `<functional>`) for such callables. It is also
cheaper: no copy support, and `const`/`noexcept` qualifiers in the signature.

### Deducing `this` (explicit object parameter)

```cpp
template <typename Self>
Tracked get(this Self&& self) { return std::forward<Self>(self).item; }
```

The object a member function is called on becomes a normal forwarding
parameter. `std::forward<Self>(self).item` is an rvalue when `get()` is called
on an rvalue `Box`, so the item is moved out; otherwise it is copied.

Before C++23 this needed two ref-qualified overloads:

```cpp
Tracked get() const& { return item; }
Tracked get() &&     { return std::move(item); }
```

### Also in C++23: simpler implicit move (P2266)

`return x;` now treats `x` as an rvalue in more cases, e.g. when `x` is an
rvalue-reference parameter. Some code that needed `return std::move(x);` before
doesn't any more.

### Compiler support

The lesson checks each feature separately and reports one that is missing:

- `std::move_only_function`: libstdc++ 12+ (GCC, and Clang on Linux), recent MSVC.
- Deducing `this`: Clang 18+, GCC 14+, recent MSVC.

GCC 13 has the first but not the second, so there exercise 9.2 shows
"Not available" and the lesson completes without it.

## Exercise 9.1: a move-only callback

**What you see:**

```
error: static assertion failed ... std::function target must be copy-constructible
```

**Solution:**

```cpp
std::move_only_function<int()> on_point = [score = std::make_unique<int>(30)] { return *score; };
```

## Exercise 9.2: move out of an rvalue object

**What you see:** a red `TODO` line `Box{}.get(): copies = 1, expected 0`.

**Solution:**

```cpp
template <typename Self>
tut::Tracked get(this Self&& self)
{
    return std::forward<Self>(self).item;
}
```

## Takeaways

- Use `std::move_only_function` for callbacks that own move-only data.
- Deducing `this` + `std::forward<Self>` replaces `&`/`&&` overload pairs.

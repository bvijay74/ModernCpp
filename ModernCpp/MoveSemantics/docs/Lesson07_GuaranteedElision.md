# Lesson 7 [C++17]: guaranteed copy elision and node handles

> Try the exercises in `lessons/L07_Cpp17_GuaranteedElision.h` first.
> This page explains the concept, then gives the solutions.

## The concept

### Guaranteed copy elision

C++17 changed what a prvalue (a temporary such as `T(5)` or the result of
`make()`) is: not an object that gets copied or moved, but a recipe that
initialises its final destination directly.

```cpp
T t = T(5);                       // no copy, no move
T make() { return T(5); }         // the caller's object is built in place
T u = make();                     // still no copy, no move
```

So a type with **no** copy and **no** move constructor (one holding a
`std::mutex` or `std::atomic`, say) can be returned from a factory function,
**as long as you return a prvalue**.

Returning a **named** local (`T t; ...; return t;`) is *named return value
optimisation* (NRVO). Compilers usually do it, but it is not guaranteed, so the
type still needs an accessible copy or move constructor.

### Node handles

`std::map`, `std::set` and the unordered containers store each element in a
node. C++17 lets you take a node out and put it into another container:

```cpp
auto node = from.extract(key);   // unlink; node is a move-only handle
to.insert(std::move(node));      // link it in elsewhere
```

The element is never copied or moved, only re-linked. You can even change a
map key through `node.key()` before re-inserting.

## Exercise 7.1: returning a non-movable type

**What you see:**

```
error: call to deleted constructor of 'Court'
```

**Solution:**

```cpp
inline Court make_court(int number)
{
    return Court(number);
}
```

## Exercise 7.2: moving a map entry without touching the value

**What you see:** red `TODO` lines, e.g. `copies = 1, expected 0`.

**Solution:**

```cpp
to.insert(from.extract(1));
```

`from.extract(1)` is already an rvalue, so no `std::move` is needed.

## Takeaways

- C++17: returning or initialising from a prvalue never copies or moves.
- Named locals still need a copy or move constructor (NRVO is optional).
- `extract` + `insert` moves map and set elements between containers for free.

# Lesson 3 [C++20]: `contains()`, `std::erase` and `std::erase_if`

> Try the exercises in `lessons/L03_Cpp20_ContainsErase.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### `contains`

Before C++20, "is this key in the map?" was `m.count(k) != 0` or
`m.find(k) != m.end()`. C++20 adds `contains(k)` to `map`, `set`,
`multimap`, `multiset` and their unordered versions. It returns a `bool`:
`true` if at least one element has that key.

### Removing elements: the erase-remove idiom

`std::remove` cannot change a container's size: it only knows iterators. It
moves the elements to keep to the front and returns the new logical end;
`erase` then removes the tail:

```cpp
v.erase(std::remove(v.begin(), v.end(), 0), v.end());   // correct
v.erase(std::remove(v.begin(), v.end(), 0));            // BUG: erases one element
```

The buggy version compiles, because `erase(iterator)` exists, and removes
just one element.

What the pieces return: `std::remove` returns an iterator to the new logical
end (the first element that should go). `erase(first, last)` and
`erase(iterator)` return an iterator to the element after the removed ones -
the basis of the hand-written loop `it = c.erase(it);`. The member
`m.erase(key)` of a map or set returns how many elements it removed (0 or 1
for `map`).

C++20 adds free functions that do the right thing for every standard
container. `std::erase_if` works for all of them (`vector`, `deque`, `string`,
`list`, `map`, `set`, `unordered_*`); `std::erase` (by value) only for the
sequence containers (`vector`, `deque`, `string`, `list`, `forward_list`) -
for a map or set, remove a key with the member `m.erase(key)`:

```cpp
std::erase(v, 0);                                         // by value (sequences)
std::erase_if(v, [](int x) { return x < 0; });           // by condition
std::erase_if(m, [](const auto& kv) { return kv.second < 1000; });   // maps
```

Both return the number of removed elements (as the container's
`size_type`), so you can tell whether anything was removed.

## Exercise 3.1: is the player there?

`has_player()` should tell whether a name is a key in the map, using C++20's
`contains()`.

**What you see:** a red `TODO` line `has_player("Ana") = "no", expected "yes"`.

<details>
<summary><b>Solution</b></summary>

```cpp
return ratings.contains(name);
```

</details>

## Exercise 3.2: the erase-remove bug

`remove_zeros()` should remove every 0 from a vector, but it uses the
erase-remove idiom incorrectly, so only one element is removed. Replace it
with the C++20 function.

**What you see:** red `TODO` lines, e.g. `readings.size() = 5, expected 3`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::erase(readings, 0);
```

</details>

## Exercise 3.3: removing from a map by condition

Remove every player rated below 1000 from the map, with one call to
`std::erase_if`.

**What you see:** red `TODO` lines, e.g. `players left = 4, expected 2`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::erase_if(ratings, [](const auto& entry) { return entry.second < 1000; });
```

For a map, the predicate receives the key/value pair. Before C++20 this
needed a hand-written loop with `it = m.erase(it)`.

</details>

## Takeaways

- `contains(key)` reads better than `count` or `find`.
- `std::erase` / `std::erase_if` replace the error-prone erase-remove idiom
  and work for every container.

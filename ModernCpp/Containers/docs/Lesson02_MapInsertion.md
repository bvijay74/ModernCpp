# Lesson 2 [C++17]: inserting into maps, and structured bindings

> Try the exercises in `lessons/L02_Cpp17_MapInsertion.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### Four ways to put a value into a map

| Call | Key is new | Key exists | Returns |
|---|---|---|---|
| `m[key] = v` | inserts | **overwrites** | a reference to the value |
| `m.insert({key, v})` | inserts | keeps the old value | `pair<iterator, bool>` |
| `m.emplace(key, args...)` | builds the value in place | keeps the old value (but may build `v` and throw it away) | `pair<iterator, bool>` |
| `m.try_emplace(key, args...)` (C++17) | builds the value in place | keeps the old value, **doesn't even build** `v` | `pair<iterator, bool>` |
| `m.insert_or_assign(key, v)` (C++17) | inserts | overwrites | `pair<iterator, bool>` |

**What the returned `pair<iterator, bool>` means:**

- `bool` (`.second`): `true` if the key was new and the element was inserted;
  `false` if the key **already existed**. For `insert`, `emplace` and
  `try_emplace` that means nothing changed; for `insert_or_assign` it means
  the existing value was overwritten.
- `iterator` (`.first`): points to the element with that key in both cases:
  the new element, or the one that was already there. `it->second` is its
  value.

`operator[]` also needs a default-constructible value type, and it inserts a
default value when you only meant to *read*. Use `find` or `at` for reading:
`at(key)` returns the value and throws `std::out_of_range` if the key is
missing.

### Structured bindings (C++17)

They give names to the parts of a pair, tuple, array or simple struct:

```cpp
auto [it, inserted] = m.insert({"Ana", 30});
for (const auto& [name, score] : m) { ... }
```

The `auto` in front applies to the hidden object that is unpacked:

- `auto [a, b] = x;` makes a **copy** of `x`, so changes don't reach `x`;
- `auto& [a, b] = x;` refers to `x` itself;
- `const auto& [a, b]` is the usual choice for read-only loops.

## Exercise 2.1: insert only if new

`register_player()` adds a player with a rating, but must not change the
rating of a player who is already registered. It returns whether the player
was new.

**What you see:** red `TODO` lines, e.g. `Ana's rating = 900, expected 1500`.

<details>
<summary><b>Solution</b></summary>

```cpp
return ratings.try_emplace(name, rating).second;
```

</details>

## Exercise 2.2: insert or overwrite, and tell me which

`set_rating()` sets the rating whether the player exists or not, and returns
whether the player was new. It currently always reports "existing".

**What you see:** a red `TODO` line `set_rating("Ben", 1200) = "existing", expected "new"`.

<details>
<summary><b>Solution</b></summary>

```cpp
auto [it, inserted] = ratings.insert_or_assign(name, rating);
(void)it;
return inserted;
```

(`return ratings.insert_or_assign(name, rating).second;` is equivalent.)

</details>

## Exercise 2.3: changing elements in a loop

`add_bonus()` should add 10 to every rating. The loop visits every player, but
the ratings in the map don't change.

**What you see:** red `TODO` lines, e.g. `Ana after the bonus = 1500, expected 1510`.

<details>
<summary><b>Solution</b></summary>

```cpp
for (auto& [name, rating] : ratings)
    rating += 10;
```

</details>

## Takeaways

- `operator[]` overwrites; `try_emplace` never does; `insert_or_assign`
  overwrites and reports whether the key was new.
- Structured bindings name the parts of pairs and structs.
- `auto [..]` copies, `auto& [..]` refers: use the reference to modify.

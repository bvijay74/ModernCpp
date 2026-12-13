# Lesson 1 [C++17]: `std::optional`, a value or nothing

> Try the exercises in `lessons/L01_Cpp17_Optional.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Functions that may have no result traditionally return a "magic" value:
`-1` for "not found", an empty string, `nullptr`. The caller has to know the
convention, and nothing stops it from using `-1` as a real age.
`std::optional<T>` (in `<optional>`) makes "maybe" part of the type:

```cpp
std::optional<int> find_age(const Ages& ages, const std::string& name)
{
    auto it = ages.find(name);
    if (it == ages.end())
        return std::nullopt;   // empty
    return it->second;         // holds a value
}
```

### Using it

| Expression | Returns / does |
|---|---|
| `if (opt)`, `opt.has_value()` | `true` if it holds a value |
| `*opt`, `opt->member` | the value; **undefined behaviour if empty** (no check) |
| `opt.value()` | the value; throws `std::bad_optional_access` if empty |
| `opt.value_or(x)` | the value, or `x` if empty (returns a copy) |
| `opt = std::nullopt;`, `opt.reset()` | makes it empty |
| `opt.emplace(args...)` | builds a new value in place and returns a reference to it |

`std::optional<T>` stores the `T` inside itself, with no heap allocation. It is
the size of `T` plus a flag. It is **not** a `T`: it doesn't convert to one,
so every use has to decide what happens when it's empty. C++23 adds
`transform`, `and_then` and `or_else` to chain operations on an optional (see
lesson 5).

## Exercise 1.1: an optional is not an int

`age` should be Zoe's age, or 0 when she isn't in the map. It is initialised
directly from `find_age()`, which returns an `std::optional<int>`.

**What you see:**

```
error: no viable conversion from 'std::optional<int>' to 'int'
```

<details>
<summary><b>Solution</b></summary>

```cpp
int age = find_age(ages, "Zoe").value_or(0);
```

</details>

## Exercise 1.2: returning "nothing"

`find_age()` should return an empty optional for a player who isn't in the
map. It returns 0, which looks like a real age.

**What you see:** a red `TODO` line `find_age(ages, "Zoe").has_value() = "true", expected "false"`.

<details>
<summary><b>Solution</b></summary>

```cpp
return std::nullopt;
```

`return {};` also gives an empty optional.

</details>

## Exercise 1.3: reading an optional safely

`describe()` should return `"score 30"` for a score of 30, and `"no score"` for
an empty optional.

**What you see:** red `TODO` lines, e.g. `describe(30) = "?", expected "score 30"`.

<details>
<summary><b>Solution</b></summary>

```cpp
if (score)
    return "score " + std::to_string(*score);
return "no score";
```

`*score` is safe here because the `if` has checked first.

</details>

## Takeaways

- `std::optional<T>` replaces magic "no result" values.
- Return `std::nullopt` for "nothing".
- Read it with `if (opt)` + `*opt`, with `value_or`, or with `value()` (which
  throws).

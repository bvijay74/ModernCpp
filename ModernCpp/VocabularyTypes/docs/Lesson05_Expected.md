# Lesson 5 [C++23]: `std::expected`, a value or the reason why not

> Try the exercises in `lessons/L05_Cpp23_Expected.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

`std::optional` (lesson 1) says *that* there is no value, not *why*.
Exceptions say why, but are invisible in the function's type and costly when
failures are common (parsing user input, say). `std::expected<T, E>` (in
`<expected>`) holds either the expected value `T` or an error `E`:

```cpp
std::expected<int, std::string> parse_rating(std::string_view text)
{
    ...
    if (bad)
        return std::unexpected("not a number");   // the error
    return value;                                 // the value
}
```

| Expression | Returns / does |
|---|---|
| `if (r)`, `r.has_value()` | `true` if it holds a value |
| `*r`, `r->member` | the value; undefined behaviour if it holds an error |
| `r.value()` | the value; throws `std::bad_expected_access<E>` (carrying the error) otherwise |
| `r.error()` | the error; undefined behaviour if it holds a value |
| `r.value_or(x)` | the value, or `x` |
| `r.transform(f)` | if a value: `expected` holding `f(value)`; if an error: the same error |
| `r.and_then(g)` | if a value: `g(value)`, which itself returns an `expected`; else the error |
| `r.or_else(h)` | if an error: `h(error)`; else the value unchanged |
| `r.transform_error(f)` | changes the error type or value; leaves a value alone |

`std::unexpected(e)` wraps an error so it can't be confused with a value
(important when `T` and `E` could be the same type). Like `optional`, an
`expected<T, E>` doesn't convert to `T`.

The monadic operations (`transform`, `and_then`, …) chain steps that may fail
without an `if` after each one. C++23 added the same operations to
`std::optional`.

Compiler support: GCC 13+ (GCC 12 lacks `transform`), libc++ 17+ (Clang,
macOS), recent Visual Studio. Clang 18 with GCC's library doesn't offer it
(that library needs a newer concepts feature than Clang 18 reports), so there
the lesson shows "Not available".

## Exercise 5.1: returning an error

`parse_rating()` turns `"1500"` into 1500. Text containing anything but digits
should produce the error `"not a number"`; right now it returns 0, which looks
like a valid rating.

**What you see:** red `TODO` lines, e.g. `parse_rating("15x0").error() = "(none)", expected "not a number"`.

<details>
<summary><b>Solution</b></summary>

```cpp
return std::unexpected("not a number");
```

`std::unexpected("…")` holds a `const char*`. The `expected<int, std::string>`
converts it into its `std::string` error.

</details>

## Exercise 5.2: chaining with `transform`

`boosted()` should parse the rating and add a bonus of 100, but only if
parsing succeeded. An error must come back unchanged.

**What you see:** red `TODO` lines, e.g. `boosted("1500") = 1500, expected 1600`.

<details>
<summary><b>Solution</b></summary>

```cpp
return parse_rating(text).transform([](int r) { return r + 100; });
```

Without `transform`:
`auto r = parse_rating(text); if (!r) return r; return *r + 100;`.

</details>

## Exercise 5.3: an expected is not an int

`rating` should be the parsed value of `"2100"`, a text that is known to be
valid. It is initialised directly from `parse_rating()`.

**What you see:**

```
error: no viable conversion from 'std::expected<int, std::string>' (aka 'expected<int, basic_string<char>>') to 'int'
```

<details>
<summary><b>Solution</b></summary>

```cpp
int rating = parse_rating("2100").value();
```

`value()` throws if parsing failed after all; `*parse_rating("2100")` would be
undefined behaviour in that case.

</details>

## Takeaways

- `std::expected<T, E>` = a value, or an error explaining why not.
- Return `std::unexpected(error)` for failures.
- `transform` and `and_then` chain steps; errors pass through untouched.

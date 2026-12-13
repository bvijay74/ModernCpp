# Lesson 4 [C++11]: `enum class`, scoped, strongly typed enumerations

> Try the exercises in `lessons/L04_Cpp11_EnumClass.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

An old-style (unscoped) `enum` has two problems:

- **Its names leak** into the surrounding scope. Two enums in one namespace
  can't both have a `Red`, and an enumerator can clash with any other name.
- **It converts silently to `int`**, so `Red + 1`, `Red == 0` and comparing a
  colour with a card suit all compile.

`enum class` fixes both:

```cpp
enum class Light { Red, Yellow, Green };
Light l = Light::Red;              // must be qualified
int n = static_cast<int>(l);       // to int: explicitly
Light m = static_cast<Light>(2);   // from int: explicitly
```

| | `enum` | `enum class` |
|---|---|---|
| Names | in the surrounding scope (`Red`; `Light::Red` also works from C++11) | only `Light::Red` |
| Converts to `int` | implicitly | only with `static_cast` |
| Underlying type | chosen by the compiler (can be fixed since C++11) | `int` unless you write `enum class Suit : char` |
| Forward declaration | only with a fixed underlying type | always possible |

`switch` works as usual. Compilers warn (`-Wswitch`) when a `switch` over an
enum misses an enumerator and has no `default`, a cheap check worth keeping.
C++20's `using enum` (lesson 6) shortens long `case` lists.

## Exercise 4.1: two enums, one name

`Light` and `Card` both declare an enumerator `Red`. As unscoped enums, both
`Red`s live in the same scope. The code below them already uses the qualified
names `Light::Red` and `Card::Red`.

**What you see:**

```
error: redefinition of enumerator 'Red'
```

<details>
<summary><b>Solution</b></summary>

```cpp
enum class Light { Red, Yellow, Green };
enum class Card { Red, Black };
```

Each `Red` now lives inside its own enum.

</details>

## Exercise 4.2: an enum class is not an int

The chosen level is to be stored as a number. `int code = chosen;` relies on
the implicit conversion that `enum class` doesn't have.

**What you see:**

```
error: cannot initialize a variable of type 'int' with an lvalue of type 'Level'
```

<details>
<summary><b>Solution</b></summary>

```cpp
int code = static_cast<int>(chosen);
```

`Level::Hard` was given the value 3, so `code` is 3. C++23 adds
`std::to_underlying(chosen)`, which converts to the enum's underlying type.

</details>

## Exercise 4.3: a switch over an enum class

`suit_name()` should return `"clubs"`, `"diamonds"`, `"hearts"` or `"spades"`.

**What you see:** red `TODO` lines, e.g. `suit_name(Suit::Hearts) = "?", expected "hearts"`.

<details>
<summary><b>Solution</b></summary>

```cpp
switch (suit) {
case Suit::Clubs:
    return "clubs";
case Suit::Diamonds:
    return "diamonds";
case Suit::Hearts:
    return "hearts";
case Suit::Spades:
    return "spades";
}
return "?";
```

The final `return` is only reached for a value outside the enumerators,
which `static_cast` makes possible. Without it, compilers warn that control
can reach the end of the function.

</details>

## Takeaways

- Prefer `enum class`: names stay inside the enum, and nothing converts
  silently.
- Convert to and from `int` with `static_cast` (or C++23's
  `std::to_underlying`).

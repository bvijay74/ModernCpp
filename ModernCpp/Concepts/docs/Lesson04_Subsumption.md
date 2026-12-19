# Lesson 4 [C++20]: overloading on concepts, subsumption

> Try the exercises in `lessons/L04_Cpp20_Subsumption.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Concepts let you overload a function for a general case and for special
cases. When several overloads match equally well, the compiler picks the
**most constrained** one:

```cpp
template <std::integral T>        std::string kind(T) { return "integer"; }
template <std::signed_integral T> std::string kind(T) { return "signed integer"; }

kind(5);    // both match; signed_integral is more constrained: "signed integer"
kind(5u);   // only the first matches: "integer"
```

### Subsumption

"More constrained" has a precise meaning. The compiler breaks each constraint
into **atomic constraints** joined by `&&` and `||`, expanding concepts into
their definitions. Constraint A **subsumes** B if, whenever A's atoms hold,
B's must hold too. `std::signed_integral<T>` is defined as
`std::integral<T> && std::is_signed_v<T>`, so it subsumes `std::integral<T>`.

- An unconstrained template is less constrained than any constrained one.
- Two atoms count as the same only if they are **the same expression at the
  same place in the source**, which in practice means they come from the same
  concept. Writing `std::is_integral_v<T>` twice, in two requires clauses,
  gives two *different* atoms. The compiler doesn't compare what they mean.

So: **build overloads from named concepts**, not from raw type traits, or the
calls become ambiguous.

Without concepts the same overload set needed mutually exclusive
`enable_if` conditions (`integral && !signed` versus `integral && signed`) or
tag dispatch.

## Exercise 4.1: the same trait, written twice

The second `kind()` overload is meant as a special case of the first. Both
use type traits, so neither subsumes the other.

**What you see:**

```
error: call to 'kind' is ambiguous
```

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
    requires std::integral<T>
std::string kind(T)
...
template <typename T>
    requires std::signed_integral<T>
std::string kind(T)
```

Because `std::signed_integral` is defined in terms of `std::integral`, the
compiler sees that the second implies the first. (`template <std::integral T>`
works the same.)

</details>

## Exercise 4.2: a special case for ranges

`describe()` handles anything and returns `"a value"`. Add an overload,
constrained with `std::ranges::sized_range`, that returns `"a range of N"`.
Vectors and strings should pick it; an `int` keeps the general version.

**What you see:** red `TODO` lines, e.g. `describe(std::vector<int>{1, 2, 3}) = "a value", expected "a range of 3"`.

<details>
<summary><b>Solution</b></summary>

```cpp
template <std::ranges::sized_range R>
std::string describe(const R& r)
{
    return "a range of " + std::to_string(std::ranges::size(r));
}
```

Both overloads take `const X&`, so they match equally well; the constrained
one wins over the unconstrained one. `std::ranges::size` returns the number of
elements of any sized range.

</details>

## Takeaways

- Among equally good matches, the most constrained overload wins.
- Subsumption compares concepts, not the meaning of expressions: overload on
  named concepts.
- An unconstrained template is the fallback for "everything else".

# Lesson 2 [C++20]: concepts and requires clauses

> Try the exercises in `lessons/L02_Cpp20_RequiresClauses.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

A **concept** is a named compile-time predicate on template arguments: a
`bool` the compiler can evaluate for any type.

```cpp
template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

static_assert(Number<int>);
static_assert(!Number<std::string>);
```

### Three ways to constrain a template

```cpp
template <Number T> T square(T x);                       // type-constraint in the parameter list
template <typename T> requires Number<T> T square(T x);  // requires clause (any bool constant expression)
Number auto square(Number auto x);                       // constrained auto (abbreviated template)
```

A requires clause can also come after the parameter list
(`T square(T x) requires Number<T>`), and can combine conditions with `&&`
and `||`.

### What constraints change

- **Errors at the call.** A call whose arguments don't satisfy the
  constraints fails at once with a message naming the unsatisfied concept,
  not with an error deep inside the template body.
- **Overload resolution.** Like SFINAE, an unsatisfied constraint removes the
  template from the candidates. Several overloads can then cover different
  kinds of types (lesson 4).
- **Questions without errors.** A requires-expression asks "would this
  compile?" and answers `true` or `false`:
  `requires(const T& x) { largest(x, x); }`. The lesson uses this to test the
  constraint.

### Standard concepts (`<concepts>`, `<iterator>`, `<ranges>`)

| Concept | True when |
|---|---|
| `std::integral<T>`, `std::signed_integral<T>`, `std::floating_point<T>` | T is that kind of built-in number |
| `std::same_as<T, U>` | T and U are the same type |
| `std::convertible_to<From, To>` | From converts implicitly (and explicitly) to To |
| `std::derived_from<D, B>` | D publicly derives from B |
| `std::equality_comparable<T>` | `==` and `!=` work |
| `std::totally_ordered<T>` | `<`, `>`, `<=`, `>=`, `==`, `!=` all work |
| `std::invocable<F, Args...>` | `std::invoke(f, args...)` compiles |
| `std::ranges::range<R>`, `std::ranges::sized_range<R>` | `begin`/`end` work; also `size` |

## Exercise 2.1: a concept is a template

`Number` is written without a template parameter list, so the compiler
doesn't know what `T` is.

**What you see** (Clang; GCC adds `C++20 concept definition syntax is 'concept <name> = <expr>'`):

```
error: expected unqualified-id
error: unknown type name 'Number'
```

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;
```

A concept can't be constrained itself, can't be specialised, and is always at
namespace scope.

</details>

## Exercise 2.2: constrain `largest`

`largest()` compares with `<`, but accepts every type. For a `Point`, which
has no `<`, the error would only appear inside the body. Add a requires
clause with `std::totally_ordered<T>`.

**What you see:** a red `TODO` line `largest accepts Point = "yes", expected "no"`.

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
    requires std::totally_ordered<T>
const T& largest(const T& a, const T& b)
```

`template <std::totally_ordered T>` says the same. Now `largest(p1, p2)` with
two `Point`s fails with "constraints not satisfied … `totally_ordered<Point>`",
and the requires-expression in the test answers `false`.

</details>

## Takeaways

- `template <typename T> concept C = expr;` names a compile-time condition.
- Constrain templates with `template <C T>`, `requires C<T>`, or `C auto`.
- An unsatisfied constraint removes the template from overload resolution,
  and errors name the concept.

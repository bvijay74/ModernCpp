# Lesson 5 [C++17]: class template argument deduction (CTAD)

> Try the exercises in `lessons/L05_Cpp17_CTAD.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Function templates always deduced their arguments; class templates didn't,
which is why `std::make_pair` and `std::make_tuple` exist. C++17 deduces a
class template's arguments from the constructor call:

```cpp
std::pair p{1, 2.5};                // std::pair<int, double>
std::vector v{1, 2, 3};             // std::vector<int>
std::array a{1, 2, 3};              // std::array<int, 3>
std::lock_guard lock(m);            // std::lock_guard<std::mutex>
```

How it works: the compiler treats each constructor as a function template
and deduces the class's parameters from the arguments.

- **Every argument must agree.** `Interval i{18, 21.5}` asks for `T = int`
  and `T = double` at once, so deduction fails. There is no "common type".
- **All or nothing.** You can't give some template arguments and deduce the
  rest: `std::pair<int> p{1, 2.5}` is an error.
- **Copying wins.** `std::vector v2{v1};` is a copy (`std::vector<int>`), not
  a vector of vectors.
- `std::vector v{};` or `std::vector v;` can't deduce anything: no argument
  mentions `T`.

### Deduction guides

When a constructor's parameters don't mention the template parameter
directly, CTAD can't deduce it. A typical case is a constructor template
taking two iterators. A **deduction guide** maps the constructor arguments to
the class type:

```cpp
template <class It>
Bag(It first, It last) -> Bag<typename std::iterator_traits<It>::value_type>;
```

It looks like a function declaration with a trailing return type, written at
namespace scope next to the class. The standard library has guides like this
one, so `std::vector v(list.begin(), list.end());` works.

C++20 adds CTAD for aggregates (structs without constructors) and for alias
templates.

## Exercise 5.1: arguments that disagree

`Interval comfort{18, 21.5}` should create a temperature interval of
`double`s. One argument is an `int` and the other a `double`. Fix the
arguments, not the class.

**What you see:**

```
error: no viable constructor or deduction guide for deduction of template arguments of 'Interval'
```

<details>
<summary><b>Solution</b></summary>

```cpp
Interval comfort{18.0, 21.5};
```

Writing the type out, `Interval<double> comfort{18, 21.5};`, also works: with
an explicit argument there is nothing to deduce, and 18 converts to `double`.

</details>

## Exercise 5.2: a deduction guide for iterators

A `Bag` is built from two iterators. Its constructor never mentions `T`, so
`Bag bag(scores.begin(), scores.end())` can't deduce it. Add a deduction
guide where the comment marks the place.

**What you see:**

```
error: no viable constructor or deduction guide for deduction of template arguments of 'Bag'
```

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename It>
Bag(It first, It last) -> Bag<typename std::iterator_traits<It>::value_type>;
```

`std::iterator_traits<It>::value_type` is the element type an iterator points
to: `int` for `std::vector<int>::iterator`, and for `int*` too.

</details>

## Takeaways

- C++17 deduces class template arguments from constructor arguments.
- All arguments must agree on each template parameter.
- When constructors don't mention `T`, write a deduction guide.

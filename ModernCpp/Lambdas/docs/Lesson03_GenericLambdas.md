# Lesson 3 [C++14]: generic lambdas and init-capture

> Try the exercises in `lessons/L03_Cpp14_GenericLambdas.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### Generic lambdas

An `auto` parameter makes the lambda's `operator()` a template. One lambda
works for every type the body supports:

```cpp
auto twice = [](auto x) { return x + x; };
twice(21);                  // int: 42
twice(std::string("ab"));   // std::string: "abab"
```

`auto&&` parameters are forwarding references (see MoveSemantics lesson 5).

### Init-capture

C++11 could only capture existing variables, by copy or reference. C++14 lets
the capture create a new member with any initialiser:

```cpp
[total = a + b] { ... }              // computed once
[name = std::move(name)] { ... }     // moved in: the lambda owns it
[n = 0]() mutable { return ++n; }    // state without an outer variable
```

### Returning lambdas

C++14 also deduces return types of normal functions: `auto make() { return
[](int x) { ... }; }` returns the lambda itself, with no `std::function` and
so no overhead.

## Exercise 3.1: a lambda for several types

`twice` should work for numbers and for strings, but its parameter only
accepts `int`.

**What you see:**

```
error: no matching function for call to object of type '(lambda at ...)'
```

<details>
<summary><b>Solution</b></summary>

```cpp
auto twice = [](auto x) { return x + x; };
```

</details>

## Exercise 3.2: a generic maximum

`larger` takes two values of any type that supports `<`, and should return the
larger one. It currently returns the first.

**What you see:** red `TODO` lines, e.g. `larger(3, 7) = 3, expected 7`.

<details>
<summary><b>Solution</b></summary>

```cpp
const auto larger = [](auto a, auto b) {
    return a < b ? b : a;
};
```

Both parameters are separate templates: `larger(3, 2.5)` would compile with
mixed types. C++20 template lambdas (lesson 5) can require the same type.

</details>

## Exercise 3.3: moving into a lambda

`make_tagger()` returns a lambda that puts a tag in front of a text. The
lambda must own its copy of the tag, moved in with an init-capture.

**What you see:** a red `TODO` line `make_tagger("[info] ")("ready") = "ready", expected "[info] ready"`.

<details>
<summary><b>Solution</b></summary>

```cpp
inline auto make_tagger(std::string tag)
{
    return [tag = std::move(tag)](const std::string& text) { return tag + text; };
}
```

</details>

## Takeaways

- `auto` parameters make generic lambdas: one lambda, many types.
- Init-capture `[name = expr]` creates a member: compute, move, or start
  state.
- Functions can return lambdas directly with `auto`.

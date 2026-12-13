# Lesson 2 [C++11]: `decltype` and trailing return types

> Try the exercises in `lessons/L02_Cpp11_Decltype.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

`decltype(e)` gives the type of an expression **without evaluating it**.
Unlike `auto`, it keeps references and `const`.

There are two rules, and the parentheses decide which one applies:

| Form | Result | Example (`int x; int& r = x; const int c = 1;`) |
|---|---|---|
| `decltype(name)` (an unparenthesised variable or member) | the **declared** type of the name | `decltype(x)` → `int`, `decltype(r)` → `int&`, `decltype(c)` → `const int` |
| `decltype(expression)`, lvalue | `T&` | `decltype((x))` → `int&`, `decltype(v[0])` → `int&` |
| `decltype(expression)`, xvalue | `T&&` | `decltype(std::move(x))` → `int&&` |
| `decltype(expression)`, prvalue | `T` | `decltype(x + 1)` → `int` |

`(x)` with extra parentheses is no longer a plain name but an expression, an
lvalue one, so it gives `int&`.

### Trailing return types

A return type that depends on the parameters can't be written in front of
the function: the parameters aren't declared yet at that point. Write `auto`
in front and the real type after the parameter list:

```cpp
template <typename T, typename U>
auto add(T a, U b) -> decltype(a + b) { return a + b; }
```

C++14 can often deduce the return type without this (lesson 3), but trailing
return types remain useful in declarations and for lambdas.

## Exercise 2.1: a return type that uses the parameters

`add()` should return whatever type `a + b` has: `add(2, 0.5)` gives a
`double`. The return type is written in front of the function and refers to
`a` and `b`.

**What you see:**

```
error: use of undeclared identifier 'a'
error: use of undeclared identifier 'b'
```

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T, typename U>
auto add(T a, U b) -> decltype(a + b)
```

</details>

## Exercise 2.2: `decltype((x))`

Two `static_assert`s state what `decltype` gives for `x` and for `(x)`. The
first is right and the second is wrong; fix the expected type, not the
expression.

**What you see:**

```
error: static assertion failed due to requirement 'std::is_same<int &, int>::value': decltype((x))
```

The message already shows the real type: `int &`.

<details>
<summary><b>Solution</b></summary>

```cpp
static_assert(std::is_same<decltype((x)), int&>::value, "decltype((x))");
```

That's why `alias` (declared as `decltype((x))`) is a reference, and changing
it changes `x`.

</details>

## Takeaways

- `decltype(name)` is the declared type; `decltype(expression)` adds `&` for
  lvalues and `&&` for xvalues.
- Extra parentheses turn a name into an expression: `decltype((x))` is
  `int&`.
- `auto f(params) -> type` puts a return type where the parameters are in
  scope.

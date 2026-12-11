# Lesson 1 [C++11]: lvalues, rvalues and rvalue references

> Try the exercises in `lessons/L01_Cpp11_RvalueReferences.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Every expression is one of two kinds:

| | What it is | Examples |
|---|---|---|
| **lvalue** | names an object that lives on; you can take its address | `x`, `name`, `v[0]`, `*p` |
| **rvalue** | a temporary that is about to disappear | `10`, `x + 1`, `std::string("hi")`, `name + "!"` |

C++11 added a reference type that binds **only to rvalues**:

| Reference | Binds to | Can modify? |
|---|---|---|
| `T&` | lvalues | yes |
| `const T&` | lvalues and rvalues | no |
| `T&&` (C++11) | rvalues | **yes** |

A temporary can't be seen by anyone else, so a function holding a `T&&` may
safely take its contents. That is the foundation of move semantics: overload a
function on `const T&` (copy from it) and `T&&` (steal from it).

Binding a temporary to `const T&` or `T&&` extends the temporary's life to the
reference's scope.

(C++11 refines this into *value categories*: lvalue, xvalue and prvalue. An
xvalue is an object being moved from, such as `std::move(x)`. Both xvalues and
prvalues bind to `T&&`.)

## Exercise 1.1: a non-const reference to a temporary

`r` should refer to the temporary value 10 and then change it. The reference
type used can't bind to a temporary. Keep the initialiser.

**What you see:**

```
error: non-const lvalue reference to type 'int' cannot bind to a temporary of type 'int'
```

**Why:** `10` is an rvalue. A plain `int&` only binds to lvalues.

<details>
<summary><b>Solution</b></summary>

```cpp
int&& r = 10;
```

(`const int& r = 10;` would compile too, but then `r += 5` wouldn't.)

</details>

## Exercise 1.2: an rvalue reference to a named variable

`rx` should be another name for the variable `x`, so that changing `rx`
changes `x`. The reference type used can't bind to a named variable.

**What you see:**

```
error: rvalue reference to type 'int' cannot bind to lvalue of type 'int'
```

<details>
<summary><b>Solution</b></summary>

`x` is an lvalue, so use an lvalue reference.

```cpp
int& rx = x;
```

</details>

## Exercise 1.3: overloading on `const&` and `&&`

`kind()` should report whether its argument is an lvalue or an rvalue. There
is only one overload, which accepts both, so everything is reported as
"lvalue".

**What you see:** red `TODO` lines, e.g.
`kind(std::string("temp")) = "lvalue", expected "rvalue"`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::string kind(std::string&&) { return "rvalue"; }
```

Overload resolution prefers `&&` for rvalues and `const&` for lvalues.

`kind(std::move(name))` picks the `&&` overload: `std::move` is just a cast
to an rvalue reference (lesson 3). Nothing is moved by it.

</details>

## Takeaways

- lvalue = has a name and lives on; rvalue = a temporary.
- `T&&` binds only to rvalues and lets you modify them.
- Overloading on `const T&` / `T&&` lets a function copy from lvalues and steal
  from rvalues.

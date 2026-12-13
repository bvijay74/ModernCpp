# Lesson 1 [C++11]: `auto`, let the compiler work out the type

> Try the exercises in `lessons/L01_Cpp11_Auto.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

`auto` declares a variable whose type is deduced from its initialiser:

```cpp
auto count = 0;               // int
auto ratio = 0.5;             // double
auto it = names.begin();      // std::vector<std::string>::iterator
auto p = std::make_unique<Player>("Ana");   // std::unique_ptr<Player>
```

It saves typing long type names, and it can't be left uninitialised, since
the type comes from the value.

### What `auto` deduces

`auto` uses the rules of template argument deduction: it **drops references
and top-level `const`**, so a plain `auto` variable is always a new object.

| Declaration | Type, when `best` is a `const std::string&` | Copy? |
|---|---|---|
| `auto a = best;` | `std::string` | yes, and not `const` |
| `auto& b = best;` | `const std::string&` | no: the `const` is kept for references |
| `const auto& c = best;` | `const std::string&` | no |
| `auto&& d = best;` | `const std::string&` (a forwarding reference) | no |

Arrays and functions decay: `auto x = "Hello";` is a `const char*`, not a
`std::string` and not an array. In C++11/14, `auto x = {5};` is a
`std::initializer_list<int>`; `auto x{5};` is an `int` since C++17.

## Exercise 1.1: `auto` without a value

`count` should be an `int` that starts at 0, declared with `auto`. It is
declared on one line and given its value on the next.

**What you see:**

```
error: declaration of variable 'count' with deduced type 'auto' requires an initializer
```

**Why:** the type of an `auto` variable comes from its initialiser; without
one there is nothing to deduce from.

<details>
<summary><b>Solution</b></summary>

```cpp
auto count = 0;
```

</details>

## Exercise 1.2: a copy instead of the element

`rename_first()` should change the name of the first player in the vector.
It runs, but the vector stays the same.

**What you see:** a red `TODO` line `players[0] after rename_first(players, "Zoe") = "Ana", expected "Zoe"`.

<details>
<summary><b>Solution</b></summary>

```cpp
auto& first = players[0];
```

`players[0]` returns a `std::string&`, but `auto` drops the reference and
copies. `auto&` keeps it.

</details>

## Exercise 1.3: a string literal is not a `std::string`

`greeting` is declared with `auto` from the literal `"Hello"`, and then text
is appended to it with `+=`.

**What you see:**

```
error: invalid operands to binary expression ('const char *' and 'const char[8]')
```

**Why:** a string literal is an array of `const char`, and `auto` makes it a
`const char*`. Pointers have no `+=` for text.

<details>
<summary><b>Solution</b></summary>

```cpp
std::string greeting = "Hello";
```

Or keep `auto` and make the initialiser a `std::string`:
`auto greeting = std::string("Hello");`. From C++14,
`using namespace std::string_literals;` allows `auto greeting = "Hello"s;`.

</details>

## Takeaways

- `auto` deduces the type from the initialiser, so it always needs one.
- Plain `auto` copies and drops `const`; write `auto&` or `const auto&` to
  refer to an existing object.
- A string literal deduces to `const char*`, not `std::string`.

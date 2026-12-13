# Lesson 3 [C++17]: `std::string_view` and `std::any`

> Try the exercises in `lessons/L03_Cpp17_StringViewAny.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### `std::string_view`

A `std::string_view` (in `<string_view>`) is a read-only **view** of characters
stored elsewhere, just a pointer and a length. A function taking
`std::string_view` accepts a `std::string`, a string literal or part of a
string, and never copies or allocates:

```cpp
void greet(std::string_view name);
greet(player_name);   // std::string: no copy
greet("Ana");         // literal: no std::string created
```

| Member | Returns |
|---|---|
| `sv.size()`, `sv.empty()` | the length, whether it is 0 |
| `sv.substr(pos, n)` | another `string_view` (no allocation, unlike `std::string::substr`); throws `std::out_of_range` if `pos > size()` |
| `sv.find(c)` | the position, or `std::string_view::npos` if not found |
| `sv.remove_prefix(n)`, `sv.remove_suffix(n)` | shrink the view (nothing is changed in the characters) |
| `sv.starts_with(x)`, `sv.ends_with(x)` (C++20) | `bool` |

The rules:

- **The characters must outlive the view.** Returning a `string_view` of a
  local `std::string`, or keeping one from a temporary string, leaves it
  dangling.
- **It may not be null-terminated.** Don't pass `sv.data()` to a function
  that expects a C string.
- **Converting to `std::string` copies**, so it is explicit:
  `std::string s(sv);`, not `std::string s = sv;`.

### `std::any`

`std::any` (in `<any>`) holds a value of any copyable type, and remembers which
type:

| Expression | Returns |
|---|---|
| `a.has_value()` | `true` unless empty |
| `a.type()` | the `std::type_info` of the held value (`typeid(void)` if empty) |
| `std::any_cast<int>(a)` | the `int` (a copy); throws `std::bad_any_cast` if it holds another type |
| `std::any_cast<int>(&a)` | a **pointer** to the `int`, or `nullptr`; never throws |

The type must match exactly: an `any` holding a `double` isn't an `int`. Large
values are stored on the heap. Prefer `std::variant` when the possible types
are known in advance; `any` is for truly open sets (plugin data,
property bags).

## Exercise 3.1: from a view to a string

The player list keeps its own copy of the name, so `copy` must be a
`std::string`. It is initialised from a `std::string_view` with `=`.

**What you see:**

```
error: no viable conversion from 'std::string_view' (aka 'basic_string_view<char>') to 'std::string' (aka 'basic_string<char>')
```

**Why:** the `std::string` constructor from a `string_view` is `explicit`. A
copy that allocates memory shouldn't happen by accident.

<details>
<summary><b>Solution</b></summary>

```cpp
std::string copy(name);
```

</details>

## Exercise 3.2: the first word, without copying

`first_word()` should return everything before the first space, or the whole
text if there is none, as a view into the original text.

**What you see:** a red `TODO` line `first_word("hello world") = "hello world", expected "hello"`.

<details>
<summary><b>Solution</b></summary>

```cpp
return text.substr(0, text.find(' '));
```

When there is no space, `find` returns `npos`, and `substr(0, npos)` means "to
the end". The returned view points into the caller's text, so it's valid as
long as that text is.

</details>

## Exercise 3.3: what's in the `any`?

`as_int()` should return the `int` stored in a `std::any`, or -1 if it holds
another type. Use the form of `any_cast` that doesn't throw.

**What you see:** a red `TODO` line `as_int(std::any(42)) = -1, expected 42`.

<details>
<summary><b>Solution</b></summary>

```cpp
if (const int* p = std::any_cast<int>(&value))
    return *p;
return -1;
```

</details>

## Takeaways

- Take text parameters as `std::string_view`: no copies, any kind of string.
- A view must not outlive its characters; turning it into a `std::string` is
  explicit.
- `std::any` holds anything; read it with `any_cast<T>(&a)` to avoid
  exceptions.

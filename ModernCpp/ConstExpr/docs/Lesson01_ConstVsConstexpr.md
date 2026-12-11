# Lesson 1 [C++11]: `const` vs `constexpr`

> Try the exercises in `lessons/L01_Cpp11_ConstVsConstexpr.h` first.
> This page explains the concept, then gives the solutions.

## The concept

| Keyword | Promise | When is the value known? |
|---|---|---|
| `const` | the variable won't change after it is initialised | at compile time **or** at runtime |
| `constexpr` | the value is known while compiling (and it is also `const`) | always at compile time; otherwise the build fails |

```cpp
int read_number();                // returns a value only known at runtime

const int a = read_number();      // OK: a is fixed after this line, but known only at runtime
constexpr int b = 10;             // OK: known at compile time
constexpr int c = read_number();  // error: the compiler can't run read_number()
```

The difference matters wherever C++ needs a value **while compiling**:

- `static_assert(condition, "message")`
- array sizes, and template arguments such as `std::array<int, N>`
- `case` labels in a `switch`
- enumerator values in an `enum`

### The C++98 integer rule

Before C++11, a `const` **integer** (or enum) initialised with a constant was
already usable at compile time:

```cpp
const int n = 5;
int buffer[n];           // OK, even in C++98
```

That rule never covered `float` or `double`, and it only applies when the
initialiser is a constant. `constexpr` (C++11) says "compile time" for every
type, explicitly, and the compiler checks it.

**Rule of thumb:** use `constexpr` when the value is known while compiling,
and `const` when it is only known at runtime but must not change afterwards.

## Exercise 1.1: a `const float` in `static_assert`

**What you see** (Clang / clang-cl):

```
error: static assertion expression is not an integral constant expression
note: read of non-constexpr variable 'g' is not allowed in a constant expression
```

**Why:** `static_assert` is checked while compiling. `g` is a `const float`,
and the C++98 rule only makes `const` *integers* usable at compile time.
`pi` works because it is `constexpr`.

**Solution:**

```cpp
constexpr float g = 9.81f;
```

## Exercise 1.2: a runtime value in a `constexpr` variable

**What you see:**

```
error: constexpr variable 'x' must be initialized by a constant expression
note: non-constexpr function 'read_number' cannot be used in a constant expression
```

**Why:** `constexpr` promises a compile-time value, but `read_number()` only
has a result when the program runs. The fix is not to make the function
`constexpr`: its value genuinely comes from the running program. The variable
must use the weaker promise.

**Solution:**

```cpp
const int x = read_number();
```

## Exercise 1.3: an array size must be a compile-time constant

**What you see:**

```
error: non-type template argument is not a constant expression
note: read of non-const variable 'size' is not allowed in a constant expression
```

**Why:** `std::array<int, size>` needs `size` while compiling. A plain `int`
can be changed later (`size = 7;`), so the compiler can't treat its value as
fixed - even though it starts out as 5.

**Solution:**

```cpp
constexpr int size = 5;
```

`const int size = 5;` would also compile, thanks to the C++98 integer rule.
`constexpr` is better: it states the intent, and the compiler checks it at
the declaration. With `const`, if someone later writes
`const int size = read_number();`, the error appears at the distant use of
`size` (the array), not at the line that caused it.

## Exercise 1.4: computing a `constexpr` from other `constexpr` values

**What you see:** a red `TODO  area = 0, expected 12` when you run the
program.

**Why:** a `constexpr` variable can be computed from other compile-time
values, and the result is again a compile-time constant. That is why `area`
can size the `cells` array.

**Solution:**

```cpp
constexpr int area = width * height;
```

## Takeaways

- `const` = "won't change". `constexpr` = "known while compiling".
- Every `constexpr` variable is `const`, but not every `const` variable is a
  compile-time constant.
- A `const` integer initialised with a constant happens to work at compile
  time; `const float` / `const double` never do. Prefer `constexpr`.

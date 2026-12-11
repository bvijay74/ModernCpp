# Lesson 2 [C++11]: lambdas are objects

> Try the exercises in `lessons/L02_Cpp11_LambdaObjects.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

The compiler turns each lambda into a small class, its *closure type*, and
creates an object of it:

```cpp
int limit = 5;
auto above = [limit](int x) { return x > limit; };
// roughly:
struct __lambda_1 {
    int limit;
    bool operator()(int x) const { return x > limit; }
};
__lambda_1 above{limit};
```

Consequences:

- **Every lambda has its own type**, even two with identical text. Store one
  in `auto`, or pass it to a template parameter.
- **`std::function<R(Args...)>`** (in `<functional>`) can hold *any* callable
  with that signature. Use it to store different lambdas in one variable, a
  container or a class member. It costs a little: a possible heap allocation
  and an indirect call.
- A default-constructed `std::function` is **empty**. Calling an empty one
  throws `std::bad_function_call`; test it first with `if (f)`.
- **`operator()` is `const`** unless the lambda is `mutable`. A `mutable`
  lambda can change its own copies and keep state between calls.
- **Dangling references:** a lambda capturing `[&x]` stores a reference. If
  it outlives `x` (returned from a function, stored for later, run on another
  thread), using it is undefined behaviour. Capture by value when in doubt.

### Immediately invoked lambdas

Calling a lambda right where it is defined lets you initialise a `const`
variable with logic that needs `if`s or loops:

```cpp
const int limit = [&] {
    if (fast) return 100;
    return 10;
}();
```

## Exercise 2.1: two lambdas, one variable

The variable `op` first holds an adding lambda, then a multiplying one. Each
lambda has its own type, so the second assignment fails.

**What you see:**

```
error: no viable overloaded '='
```

**Why:** `op` has the type of the first lambda; the second lambda has a
different type.

<details>
<summary><b>Solution</b></summary>

```cpp
std::function<int(int, int)> op = [](int a, int b) { return a + b; };
```

</details>

## Exercise 2.2: a lambda with state

`make_counter()` returns a lambda that returns 1, 2, 3, … on successive calls.
Each counter needs its own count, stored inside the lambda.

**What you see:** red `TODO` lines, e.g. `first call = 0, expected 1`.

<details>
<summary><b>Solution</b></summary>

```cpp
inline std::function<int()> make_counter()
{
    int n = 0;
    return [n]() mutable { return ++n; };
}
```

`[&n]` would compile but dangle: `n` dies when `make_counter` returns. In
C++14 you can write `[n = 0]() mutable { return ++n; }` (lesson 3).

</details>

## Exercise 2.3: initialising a `const`

Initialise the `const` variable `grade` with an immediately invoked lambda
that chooses "A", "B" or "C" from the score.

**What you see:** red `TODO` lines, e.g. `grade_for(95) = "?", expected "A"`.

<details>
<summary><b>Solution</b></summary>

```cpp
const std::string grade = [score] {
    if (score >= 90)
        return "A";
    if (score >= 75)
        return "B";
    return "C";
}();
```

All `return`s give `const char*`, so the lambda's return type is deduced;
the `std::string` is built from it.

</details>

## Takeaways

- A lambda is an object of a unique class type; captures are its members.
- `std::function` stores any callable of a given signature.
- `mutable` lets a lambda change its own copies.
- Never let a by-reference capture outlive the variable.

# Lesson 6 [C++23]: recursive lambdas with deducing `this`

> Try the exercises in `lessons/L06_Cpp23_RecursiveLambdas.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

A lambda can't call itself by name: while the lambda is being written, the
variable that will hold it is not usable yet.

Before C++23 the workarounds were:

```cpp
std::function<int(int)> fib = [&fib](int n) { ... fib(n - 1) ... };   // slow, can dangle
auto fib = [](auto& self, int n) -> int { ... self(self, n - 1) ... };
fib(fib, 10);                                                          // awkward
```

C++23 *deducing this* (an **explicit object parameter**) makes the lambda
object available as a normal first parameter:

```cpp
auto fib = [](this auto self, int n) -> int {
    return n < 2 ? n : self(n - 1) + self(n - 2);
};
fib(10);   // the caller doesn't pass self
```

The explicit return type (`-> int`) is needed: the compiler can't deduce a
type from a body that calls itself.

C++23 also adds `static` lambdas, `[](int x) static { return x * 2; }`, for
lambdas without captures; they have no hidden object pointer.

Compiler support: Clang 18+, GCC 14+ and recent MSVC. On GCC 13 this lesson
shows "Not available".

## Exercise 6.1: a lambda that calls itself

`fib` computes Fibonacci numbers by calling itself by name, which a lambda
can't do. Give the lambda an explicit object parameter and recurse through it.

**What you see:**

```
error: variable 'fib' declared with deduced type 'auto' cannot appear in its own initializer
```

<details>
<summary><b>Solution</b></summary>

```cpp
auto fib = [](this auto self, int n) -> int { return n < 2 ? n : self(n - 1) + self(n - 2); };
```

</details>

## Exercise 6.2: recursion on digits

`digit_sum` should add up the decimal digits of n recursively: the last digit
plus the digit sum of the rest.

**What you see:** red `TODO` lines, e.g. `digit_sum(1234) = 1234, expected 10`.

<details>
<summary><b>Solution</b></summary>

```cpp
return n < 10 ? n : n % 10 + self(n / 10);
```

</details>

## Takeaways

- `this auto self` gives a lambda access to itself: recursion without
  `std::function`.
- A recursive lambda needs an explicit return type.

# Lesson 5 [C++20]: template lambdas, and stateless lambdas as types

> Try the exercises in `lessons/L05_Cpp20_TemplateLambdas.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### Template lambdas

A generic lambda's `auto` parameter gives its type no name. To use the type
inside the body you needed `decltype` gymnastics. C++20 lets lambdas have a
template parameter list:

```cpp
auto total = []<typename T>(const std::vector<T>& values) {
    T sum{};
    for (const T& v : values) sum += v;
    return sum;
};
```

This also restricts the argument (only `std::vector`s here) and can force two
parameters to have the same type: `[]<typename T>(T a, T b)`.

### Stateless lambdas as types

In C++20 a lambda **without captures** is default-constructible and
assignable, and lambdas may appear in `decltype`. So a lambda's type can be
used where a type is expected, for example as a container's comparison:

```cpp
auto by_length = [](const std::string& a, const std::string& b) { return a.size() < b.size(); };
std::set<std::string, decltype(by_length)> words;   // C++20
```

Before C++20 you had to pass the lambda object to the constructor:
`std::set<std::string, decltype(by_length)> words(by_length);`.

## Exercise 5.1: naming the element type

`total` adds up the elements of a vector of any element type, and its body
needs that type, `T`. With an `auto` parameter, `T` has no name.

**What you see:**

```
error: unknown type name 'T'
```

<details>
<summary><b>Solution</b></summary>

```cpp
auto total = []<typename T>(const std::vector<T>& values) {
```

</details>

## Exercise 5.2: a set ordered by a lambda

The set should keep its words ordered by length, not alphabetically. The
comparison lambda already exists: use it as the set's comparison type.

**What you see:** red `TODO` lines, e.g. `first word = "banana", expected "fig"`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::set<std::string, decltype(by_length)> words;
```

Careful: the set considers two words with the same length *equal*, so it
would keep only one of them. To keep both, also compare the text when the
lengths are equal.

</details>

## Takeaways

- `[]<typename T>(...)` names the types of a generic lambda.
- Capture-less lambdas can be used as types (`decltype(lambda)`) in C++20.

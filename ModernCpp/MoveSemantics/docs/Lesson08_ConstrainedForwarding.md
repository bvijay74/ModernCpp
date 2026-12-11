# Lesson 8 [C++20]: constraining forwarding constructors, pack init-capture

> Try the exercises in `lessons/L08_Cpp20_ConstrainedForwarding.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### The greedy forwarding constructor

```cpp
class Wrapper {
public:
    template <typename T> explicit Wrapper(T&& x) : item_(std::forward<T>(x)) {}
    // the copy constructor Wrapper(const Wrapper&) is generated implicitly
};

Wrapper original(...);
Wrapper copy(original);
```

`original` is a **non-const** lvalue. The template with `T = Wrapper&` is an
exact match; the copy constructor needs `Wrapper&` → `const Wrapper&`. The
template wins and tries to build a `Tracked` from a `Wrapper`.

The fix is to constrain the template. C++20 concepts make this readable:

```cpp
template <typename T>
    requires std::constructible_from<tut::Tracked, T>
explicit Wrapper(T&& x);
```

(Before C++20 the same needed `std::enable_if` in a template parameter.)

### Pack init-capture

C++14 init-capture (lesson 6) works for single variables. C++20 extends it to
packs, so a lambda can move all its arguments in:

```cpp
template <typename... Args>
auto later(Args&&... args)
{
    return [...args = std::forward<Args>(args)] { return f(args...); };
}
```

## Exercise 8.1: the hijacked copy

`Wrapper` has a forwarding constructor template. Copying a non-const `Wrapper`
picks that template instead of the copy constructor, and the build fails.

**What you see:**

```
error: no matching constructor for initialization of 'tut::Tracked'
note: in instantiation of function template specialization
      'l08::Wrapper::Wrapper<l08::Wrapper &>' requested here
```

The note shows `T = Wrapper&`: the template was chosen for the copy.

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
    requires std::constructible_from<tut::Tracked, T>
explicit Wrapper(T&& x) : item_(std::forward<T>(x))
{
}
```

Now the template is not viable for a `Wrapper` argument, and the copy
constructor is used.

</details>

## Exercise 8.2: moving a pack into a lambda

`later()` packs its arguments into a lambda to be called later. The capture
copies every argument: move them in instead.

**What you see:** a red `TODO` line `copies while packing the lambda = 2, expected 0`.

<details>
<summary><b>Solution</b></summary>

```cpp
return [... args = std::forward<Args>(args)] { return join(args...); };
```

</details>

## Takeaways

- An unconstrained forwarding constructor beats the copy constructor for
  non-const lvalues. Constrain it.
- `requires` clauses (C++20) are the readable way to constrain templates.
- `[...args = std::forward<Args>(args)]` moves a whole pack into a lambda.

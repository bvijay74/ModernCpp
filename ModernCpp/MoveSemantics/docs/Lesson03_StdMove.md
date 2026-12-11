# Lesson 3 [C++11]: `std::move` and move-only types

> Try the exercises in `lessons/L03_Cpp11_StdMove.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

`std::move(x)` **moves nothing**. It is a cast,
`static_cast<T&&>(x)`, that says "you may steal from `x`". The actual move
happens in whatever receives it, if that has a `T&&` overload.

Use it when you pass on a **named** object you no longer need:

```cpp
names.push_back(std::move(name));   // name is moved-from afterwards
```

Don't use it on `return local;`. A returned local is moved (or elided)
automatically, and `return std::move(local);` can even prevent copy elision.
Clang and GCC warn about that (`-Wpessimizing-move`).

**Moved-from objects:** valid but unspecified. You can destroy them or assign
a new value; don't rely on their contents.

**Move-only types** such as `std::unique_ptr`, `std::thread` and
`std::fstream` delete their copy constructor. A missing `std::move` is then a
compile error rather than a silent copy.

**`const` blocks moving:** `std::move(constObj)` is a `const T&&`, which only
matches `T(const T&)`, so you get a silent copy.

## Exercise 3.1: passing a `unique_ptr`

`keep()` takes ownership of a `std::unique_ptr`. Passing the variable `box` as
it is asks for a copy, which `unique_ptr` doesn't allow.

**What you see:**

```
error: call to deleted constructor of 'std::unique_ptr<int>'
note: passing argument to parameter 'p' here
```

<details>
<summary><b>Solution</b></summary>

```cpp
int value = keep(std::move(box));
```

`box` is empty afterwards: ownership went to `keep`.

</details>

## Exercise 3.2: returning a member

`release()` should hand the `unique_ptr` stored in a member over to the
caller. Returning a member doesn't move it automatically.

**What you see:** the same `call to deleted constructor` error, at `return item_;`.

**Why:** only *local variables and parameters* are moved automatically on
`return`. `item_` is a member: it lives on after the function returns.

<details>
<summary><b>Solution</b></summary>

```cpp
std::unique_ptr<int> release() { return std::move(item_); }
```

</details>

## Exercise 3.3: a sink parameter

`Track` takes its sample by value and stores it in a member. Inside the
constructor the parameter has a name, so storing it copies.

**What you see:** a red `TODO` line `copies while building a Track = 1, expected 0`.

**Why:** taking the parameter by value is a good pattern: callers with a
temporary move it in, callers with an lvalue copy it. But inside the
constructor `s` has a name, so it is an lvalue, and `sample_(s)` copies.

<details>
<summary><b>Solution</b></summary>

```cpp
explicit Track(tut::Tracked s) : sample_(std::move(s)) {}
```

</details>

## Exercise 3.4: `const` stops a move

`make_moved()` calls `std::move`, yet the program reports a copy. Look at how
`a` is declared.

**What you see:** a red `TODO` line `copies in make_moved() = 1, expected 0`.

<details>
<summary><b>Solution</b></summary>

Remove `const`:

```cpp
tut::Tracked a("melody");
```

</details>

## Takeaways

- `std::move` is a cast; the receiving constructor or assignment does the move.
- Use it for named objects you are done with, and for members you return.
- Don't write `return std::move(local);`.
- A `const` object can't be moved from.

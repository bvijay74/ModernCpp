# Lesson 3 [C++11]: `constexpr` constructors and literal types

> Try the exercises in `lessons/L03_Cpp11_LiteralTypes.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Your own classes can be used at compile time when they are **literal types**:

- the class has at least one `constexpr` constructor (other than copy/move),
- its destructor is trivial (C++20 also allows a `constexpr` destructor),
- all data members are literal types themselves.

Then you can write `constexpr Size kScreen(1920, 1080);` and call its
`constexpr` member functions in `static_assert`, array sizes and other
constant expressions.

```cpp
class Size {
public:
    constexpr Size(int w, int h) : w_(w), h_(h) {}   // C++11: empty body
    constexpr int area() const { return w_ * h_; }
private:
    int w_, h_;
};
constexpr Size kScreen(1920, 1080);
static_assert(kScreen.area() == 2073600, "");
```

C++11 details:

- A `constexpr` constructor's body must be empty: initialise the members in
  the initialiser list.
- A `constexpr` member function is implicitly `const` in C++11 (no longer in
  C++14, see lesson 4). Write `const` anyway: it compiles the same in every
  standard.

## Exercise 3.1: a constructor that isn't `constexpr`

`kScreen` is a `constexpr` object of the class `Size`, but a `Size` can't be
created at compile time yet. Fix the class, not the variable.

**What you see** (four times, one for each use of `Size`):

```
error: constexpr variable cannot have non-literal type 'const Size'
note: 'Size' is not literal because it is not an aggregate and has no constexpr
      constructors other than copy or move constructors
```

Clang also reports `constexpr function's return type 'Size' is not a literal
type` at `scaled()` (exercise 3.3). That error has the same cause and goes away
with this fix.

**Why:** without a `constexpr` constructor the compiler can't create a `Size`
while compiling, so `Size` isn't a literal type.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr Size(int width, int height) : width_(width), height_(height) {}
```

</details>

## Exercise 3.2: a member function that isn't `constexpr`

Now that the object is `constexpr`, a `static_assert` calls its `perimeter()`
member function. Make that member function usable at compile time.

**What you see:**

```
error: static assertion expression is not an integral constant expression
note: non-constexpr function 'perimeter' cannot be used in a constant expression
```

**Why:** the object is `constexpr`, but each member function you call at
compile time must be `constexpr` too.

<details>
<summary><b>Solution</b></summary>

```cpp
constexpr int perimeter() const { return 2 * (width_ + height_); }
```

</details>

## Exercise 3.3: returning a new object

`scaled()` should return a new `Size` with both sides multiplied by `factor`.
It must stay a single `return` statement for C++11.

**What you see:** red `TODO` lines, e.g. `kBigTile.width() = 3, expected 6`.

<details>
<summary><b>Solution</b></summary>

Construct and return a new `Size`. One `return` statement keeps
it valid C++11.

```cpp
constexpr Size scaled(int factor) const
{
    return Size(width_ * factor, height_ * factor);
}
```

</details>

## Takeaways

- A class with a `constexpr` constructor and a trivial destructor is a
  literal type: its objects can be `constexpr`.
- Each member function used at compile time must be `constexpr`.
- `constexpr` functions can take and return literal class types by value.

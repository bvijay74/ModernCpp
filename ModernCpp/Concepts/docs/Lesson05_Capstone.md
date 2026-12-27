# Lesson 5 [C++20]: capstone, a generic shape library

> Try the exercises in `lessons/L05_Capstone.h` first.
> This page explains the ideas, then gives the solutions, hidden until you
> click **Solution**.

## The idea

A geometry library that works for **any** shape type, including ones
written later by someone else, without a common base class and without
virtual functions. A concept says what "a shape" is; every function accepts
exactly the types that satisfy it.

What a user of the library sees when they pass the wrong thing:

- **Unconstrained:** `report(Text{"hi"})` fails *inside* `report()`, with
  "no member named 'area' in 'Text'", pointing at library code.
- **Constrained:** it fails at the call, with "no matching function for call
  to 'report'… constraints not satisfied… because 'Text' does not satisfy
  'Shape'… because 's.area()' would be invalid". It points at the user's code
  and says what is missing.

All parts are geometry; the shapes are circles and rectangles.

## 5.1 The `Shape` concept

A shape provides `area()` and `perimeter()` on a `const` object, both
returning something convertible to `double`. `Text` has neither; a `Window`
has an area but no perimeter.

**Your task:** Define `Shape` with a requires-expression. The test checks
`Circle` and `Rectangle` (shapes) and `Text` and `Window` (not shapes).

<details>
<summary><b>Solution</b></summary>

```cpp
template <typename T>
concept Shape = requires(const T& s) {
    { s.area() } -> std::convertible_to<double>;
    { s.perimeter() } -> std::convertible_to<double>;
};
```

</details>

## 5.2 `total_area()`

`total_area()` is already constrained with `template <Shape S>`, so it only
accepts vectors of shapes.

**Your task:** Return the sum of the areas of all shapes in the vector. The
test uses two rectangular rooms, 4 × 3 and 2.5 × 2: 17 in total.

<details>
<summary><b>Solution</b></summary>

```cpp
double sum = 0.0;
for (const S& s : shapes)
    sum += s.area();
return sum;
```

Inside a constrained template, the compiler doesn't check that you only use
what the concept promises. Using something `Shape` doesn't require (say,
`s.name()`) would still compile for types that happen to have it. Keep the
body to the concept's requirements.

</details>

## 5.3 `report()`: shapes only

`report()` uses `area()` and `perimeter()` but accepts any type, so a `Text`
fails deep inside its body.

**Your task:** Constrain `report()` so that it accepts only `Shape`s. The test
checks a rectangle's report, and asks whether `report` accepts a `Circle`
(yes) and a `Text` (no).

<details>
<summary><b>Solution</b></summary>

```cpp
template <Shape S>
std::string report(const S& s)
```

</details>

## Ideas to extend it

- Add a `Triangle` with three sides (Heron's formula for the area). No change
  to the library is needed: it satisfies `Shape`, so every function accepts
  it.
- Add `concept Scalable = Shape<T> && requires(T s, double f) { s.scale(f); };`
  and an overload of a `grow()` function for it. Check that subsumption picks
  it over a plain `Shape` overload.
- Compare with the classic design: an abstract base class `Shape` with virtual
  `area()`, and `std::vector<std::unique_ptr<Shape>>`. Concepts give static
  polymorphism (one type per vector, no virtual calls); a base class gives
  runtime polymorphism (mixed shapes in one vector).

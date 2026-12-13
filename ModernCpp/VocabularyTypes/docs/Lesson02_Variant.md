# Lesson 2 [C++17]: `std::variant`, one of several types

> Try the exercises in `lessons/L02_Cpp17_Variant.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

`std::variant<A, B, C>` (in `<variant>`) holds exactly **one** value whose type
is one of the alternatives. It is a type-safe `union`: it always knows which
type it holds, and it destroys the old value properly when you assign a new
one.

```cpp
using Shape = std::variant<Circle, Square>;
Shape s = Circle{2.0};
s = Square{3.0};   // the Circle is destroyed, now it holds a Square
```

| Expression | Returns / does |
|---|---|
| `s.index()` | the position of the held alternative (0 for `Circle`, 1 for `Square`) |
| `std::holds_alternative<Square>(s)` | `true` if it holds a `Square` |
| `std::get<Square>(s)`, `std::get<1>(s)` | a reference to the `Square`; throws `std::bad_variant_access` if it holds something else |
| `std::get_if<Square>(&s)` | a **pointer** to the `Square`, or `nullptr`; never throws |
| `std::visit(visitor, s)` | calls `visitor(held value)` and returns its result |
| `s.emplace<Square>(args...)` | builds a new `Square` in place |

A default-constructed variant holds a default-constructed **first**
alternative. Use `std::monostate` as the first alternative for "empty".

### `std::visit`

The visitor must be callable with **every** alternative, and all calls must
return the same type, or the program doesn't compile. That is the strength of
a variant over a hand-written `switch` on a type code: adding a new
alternative turns every visit that forgot it into a compile error. The
`overloaded` helper combines one lambda per alternative (Lambdas tutorial,
lesson 4).

## Exercise 2.1: a visitor that forgot a type

`area()` visits a `Shape`, but the visitor only has a lambda for `Circle`.
Add one for `Square` (its area is `side * side`).

**What you see** (with libc++; the message differs between libraries):

```
error: static assertion failed due to requirement 'is_invocable_v<l02::overloaded<(lambda ...)>, const l02::Square &>': `std::visit` requires the visitor to be exhaustive
```

<details>
<summary><b>Solution</b></summary>

```cpp
return std::visit(overloaded{
                      [](const Circle& c) { return 3.14159 * c.radius * c.radius; },
                      [](const Square& s) { return s.side * s.side; },
                  },
                  shape);
```

</details>

## Exercise 2.2: which alternative?

`count_circles()` should return how many shapes in the vector are circles.

**What you see:** a red `TODO` line `count_circles(shapes) = 0, expected 2`.

<details>
<summary><b>Solution</b></summary>

```cpp
int circles = 0;
for (const Shape& shape : shapes)
    if (std::holds_alternative<Circle>(shape))
        ++circles;
return circles;
```

Or with `std::count_if` and a lambda.

</details>

## Exercise 2.3: access without exceptions

`side_or_zero()` should return the side if the shape is a `Square`, and 0
otherwise. Use `std::get_if`, which can't throw.

**What you see:** a red `TODO` line `side_or_zero(Square{3}) = 0.0, expected 3.0`.

<details>
<summary><b>Solution</b></summary>

```cpp
if (const Square* s = std::get_if<Square>(&shape))
    return s->side;
return 0.0;
```

Note the `&`: `get_if` takes a pointer to the variant.

</details>

## Takeaways

- `std::variant` holds one of a fixed set of types, and knows which.
- `std::visit` forces you to handle every alternative.
- `holds_alternative` asks, `get` throws, `get_if` returns `nullptr`.

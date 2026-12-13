# Lesson 3 [C++11]: member initialisers, delegating and inheriting constructors

> Try the exercises in `lessons/L03_Cpp11_Constructors.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### Default member initialisers

A member can get its default value where it is declared:

```cpp
class Clock {
    int hours_ = 0;
    int minutes_ = 0;
};
```

Every constructor that doesn't initialise the member itself uses this value.
Repeating defaults in each constructor is no longer needed, and a new
constructor can't forget a member.

### Delegating constructors

A constructor can hand all the work to another constructor of the same class,
in its initialiser list:

```cpp
Clock(int h, int m) : hours_(h), minutes_(m) {}
explicit Clock(int h) : Clock(h, 0) {}
```

The delegation must be the only item in the initialiser list. The body runs
after the target constructor has finished.

**The trap:** writing `Clock(h, 0);` *inside the body* compiles, but it
creates a temporary `Clock` that is thrown away at once. The object being
constructed keeps its default values.

### Inheriting constructors

A derived class doesn't get its base class's constructors automatically.
`using Base::Base;` makes them all available, as if written by hand:

```cpp
struct Waypoint : Point {
    using Point::Point;      // Waypoint(int, int) now exists
    std::string name = "unnamed";
};
```

Members of the derived class are initialised with their default member
initialisers.

## Exercise 3.1: delegating, not constructing a temporary

`Clock(7)` should mean 7 o'clock, the same as `Clock(7, 0)`. The constructor
compiles, but the clock stays at 0:00.

**What you see:** a red `TODO` line `Clock(7).hours() = 0, expected 7`.

<details>
<summary><b>Solution</b></summary>

```cpp
explicit Clock(int h) : Clock(h, 0) {}
```

</details>

## Exercise 3.2: a derived class without the base's constructors

A `Waypoint` is a `Point` with a name, and should be constructible exactly
like a `Point`: `Waypoint summit(4, 7);`.

**What you see** (Clang, C++11 to C++17):

```
error: no matching constructor for initialization of 'Waypoint'
```

From C++20 the message is `no viable conversion from 'int' to 'Point'`: C++20
also allows initialising an aggregate with parentheses, and the compiler
tries that.

<details>
<summary><b>Solution</b></summary>

```cpp
struct Waypoint : Point {
    using Point::Point;
    std::string name = "unnamed";
};
```

</details>

## Takeaways

- Give members their defaults where they are declared.
- Delegate in the initialiser list (`: Clock(h, 0)`), never in the body.
- `using Base::Base;` inherits all of the base class's constructors.

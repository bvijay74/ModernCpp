# Lesson 1 [C++11]: `= default` and `= delete`

> Try the exercises in `lessons/L01_Cpp11_DefaultDelete.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

The compiler generates some member functions when you don't write them: the
default constructor, the copy and move operations, and the destructor (the
"special member functions"). C++11 lets you state explicitly what you want.

### `= default`

`= default` asks for the compiler-generated version:

```cpp
struct Point {
    Point() = default;              // back again, despite the other constructor
    Point(int px, int py) : x(px), y(py) {}
    int x = 0;
    int y = 0;
};
```

The default constructor is generated only if the class declares **no**
constructor at all. Write any other constructor and it disappears;
`= default` brings it back, with the members' default values.
`virtual ~Base() = default;` is the usual way to write an empty virtual
destructor.

### `= delete`

`= delete` declares a function that may not be called. Any call is a
compile error that names the function:

```cpp
Ticket(const Ticket&) = delete;              // not copyable
Ticket& operator=(const Ticket&) = delete;
void set_volume(double) = delete;            // works for any function
```

A deleted function still **takes part in overload resolution**. If it is the
best match, the call fails; it doesn't quietly convert to another
overload. `set_volume(7.5)` picks the deleted `double` overload, instead of
converting 7.5 to the `int` 7. Before C++11 the trick was to declare the
function `private` and never define it, which gave a confusing error, often
only at link time.

## Exercise 1.1: passing a non-copyable object

A `Ticket` can't be copied: its copy constructor is deleted. `print()` only
reads the ticket, but takes it by value, which asks for a copy.

**What you see:**

```
error: call to deleted constructor of 'Ticket'
```

<details>
<summary><b>Solution</b></summary>

```cpp
inline std::string print(const Ticket& ticket)
```

A reference doesn't copy, so the deleted constructor isn't needed.

</details>

## Exercise 1.2: the default constructor that disappeared

`Point origin;` needs a default constructor. `Point` has a constructor taking
two `int`s, so the compiler no longer generates one. The members already have
default values.

**What you see:**

```
error: no matching constructor for initialization of 'Point'
```

<details>
<summary><b>Solution</b></summary>

```cpp
Point() = default;
```

`origin` then uses the default member initialisers: `x = 0`, `y = 0`.

</details>

## Exercise 1.3: forbidding a conversion

`set_volume()` takes whole steps from 0 to 10. A call with `7.5` should not
compile, but right now 7.5 is converted to 7 without a word. The test checks
at compile time which calls would compile.

**What you see:** a red `TODO` line `set_volume(7.5) compiles? = "yes", expected "no"`.

<details>
<summary><b>Solution</b></summary>

```cpp
void set_volume(double) = delete;
```

`set_volume(7.5)` now selects the deleted `double` overload, an exact match,
and fails. `set_volume(7)` still picks the `int` version. A `float` argument
would also choose the `double` overload (a promotion beats a conversion), so
it is rejected too.

</details>

## Takeaways

- `= default` asks for the generated version, for example a default
  constructor next to your own constructors.
- `= delete` forbids a function: copies, conversions, any overload.
- A deleted overload is still found, so it blocks the silent conversion that
  would otherwise happen.

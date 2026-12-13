# Lesson 6 [C++20]: designated initialisers and `using enum`

> Try the exercises in `lessons/L06_Cpp20_DesignatedInit.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### Designated initialisers

Initialising a struct with `{"Game", 800, 600, true}` only works if you
remember the order of the members, and a reader can't tell which number is
which. Designated initialisers name the members:

```cpp
struct Window {
    std::string title = "Untitled";
    int width = 800;
    int height = 600;
    bool fullscreen = false;
};

Window w{.title = "Game", .fullscreen = true};   // width and height keep 800, 600
```

The rules, stricter than in C, where the feature comes from:

- **Only for aggregates:** no user-declared constructors, no private or
  protected data members, no virtual functions.
- **Declaration order:** the designators must follow the order of the
  members. GCC rejects other orders; Clang only warns.
- Each member at most once; no mixing of designated and positional values;
  no array designators (`[2] = x`) and no nested designators (`.pos.x`).
- Members you leave out get their default member initialiser, or are
  value-initialised (0, `false`, empty).

### `using enum`

`using enum Suit;` (C++20) brings the enumerators of an `enum class` into the
current scope, which is useful in a `switch` that would otherwise repeat the
enum's name in every `case`:

```cpp
switch (suit) {
    using enum Suit;
    case Clubs:  return "clubs";
    case Hearts: return "hearts";
    ...
}
```

The `enum class` itself stays scoped everywhere else.

## Exercise 6.1: designated initialisers need an aggregate

`Camera close_up{.zoom = 2.5};` should create a camera with zoom 2.5 and the
default angle. `Camera` has a constructor that only sets the default values,
but any user-declared constructor stops a class from being an aggregate.

**What you see:**

```
error: initialization of non-aggregate type 'Camera' with a designated initializer list
```

<details>
<summary><b>Solution</b></summary>

```cpp
struct Camera {
    double zoom = 1.0;
    int angle = 0;
};
```

The default member initialisers do the constructor's job, and `Camera` is
an aggregate again.

</details>

## Exercise 6.2: naming the members you set

`game_window()` should return a window titled `"Game"`, in full screen, with
the default width and height.

**What you see:** red `TODO` lines, e.g. `game.title = "Untitled", expected "Game"`.

<details>
<summary><b>Solution</b></summary>

```cpp
return Window{.title = "Game", .fullscreen = true};
```

</details>

## Takeaways

- `T{.member = value}` names what you set; the rest keep their defaults.
- Only aggregates, and only in declaration order.
- `using enum E;` shortens `switch` statements over an `enum class`.

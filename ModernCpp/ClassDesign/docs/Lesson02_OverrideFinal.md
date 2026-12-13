# Lesson 2 [C++11]: `override` and `final`

> Try the exercises in `lessons/L02_Cpp11_OverrideFinal.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

A function in a derived class overrides a virtual function only if its
signature matches **exactly**: the same parameter types, the same `const`, the
same reference qualifier. The return type may only differ in a covariant way.
If anything else differs, the derived function is a *new* function that
**hides** the base one, and calls through a base reference or pointer still
run the base version. It compiles without an error.

C++11 adds two context-sensitive keywords:

| Keyword | Where | Meaning |
|---|---|---|
| `override` | after a member function's parameter list | "this overrides a base function". An error if it doesn't. |
| `final` | after a virtual function | no derived class may override it |
| `final` | after a class name | no class may derive from it |

Write `override` on every overriding function: the compiler then checks your
intent. With `override`, the `virtual` keyword on the override is
unnecessary. `final` lets the compiler devirtualise calls, and documents that
a class wasn't designed to be extended.

GCC and Clang warn about hidden virtual functions with `-Woverloaded-virtual`
(part of `-Wall`). Visual Studio doesn't warn at its default level, so there
`override` is the only guard.

## Exercise 2.1: `override` that doesn't override

`Drum::sound()` is marked `override`, but its signature isn't quite the one
in `Instrument`. Fix the drum's function, not the base class.

**What you see:**

```
error: non-virtual member function marked 'override' hides virtual member function
```

**Why:** `Instrument::sound()` is a `const` member function; `Drum::sound()`
isn't, so it's a different function.

<details>
<summary><b>Solution</b></summary>

```cpp
std::string sound() const override { return "boom"; }
```

</details>

## Exercise 2.2: the silent bug without `override`

`Guitar::name()` was meant to override `Instrument::name()`, but called
through an `Instrument&` the base version still runs. It compiles: there is
no `override` to catch the mistake.

**What you see:** a red `TODO` line `as_guitar.name() = "instrument", expected "guitar"`.
GCC and Clang also warn, for example
`warning: 'l02::Guitar::name' hides overloaded virtual function [-Woverloaded-virtual]`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::string name() const override { return "guitar"; }
```

`const` makes it override; `override` makes the compiler check it from now
on.

</details>

## Exercise 2.3: deriving from a `final` class

`Piano` is `final`, but `GrandPiano` derives from it. `GrandPiano` doesn't need
anything from `Piano`: make it derive from `Instrument` instead.

**What you see:**

```
error: base 'Piano' is marked 'final'
```

(Clang also reports follow-on errors in `GrandPiano`, which go away with the
fix.)

<details>
<summary><b>Solution</b></summary>

```cpp
struct GrandPiano : Instrument {
```

</details>

## Takeaways

- Overriding needs an exact signature match, including `const`.
- `override` turns a silent mismatch into a compile error: write it every
  time.
- `final` closes a class or a virtual function for further derivation.

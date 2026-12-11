# Lesson 5 [C++11]: forwarding references and `std::forward`

> Try the exercises in `lessons/L05_Cpp11_PerfectForwarding.h` first.
> This page explains the concept, then gives the solutions.

## The concept

In a function template, `T&&` with a **deduced** `T` is a *forwarding
reference*. It accepts anything, and `T` records what was passed:

| Call | `T` | Parameter type |
|---|---|---|
| `add(store, verse)` (lvalue) | `Tracked&` | `Tracked&` |
| `add(store, Tracked("x"))` (rvalue) | `Tracked` | `Tracked&&` |

This works by **reference collapsing**: `Tracked& &&` becomes `Tracked&`.

Inside the function the parameter has a name, so it is always an lvalue.
`std::forward<T>(item)` restores the original category: an lvalue stays an
lvalue (copy), an rvalue becomes an rvalue (move). This is **perfect
forwarding**, how `emplace_back`, `std::make_unique` and `std::make_shared`
pass your arguments on to a constructor.

| You have | Use |
|---|---|
| `T&&` of a fixed type, e.g. `std::string&&` | `std::move` |
| `T&&` with deduced `T` (forwarding reference) | `std::forward<T>` |

Not every `T&&` is a forwarding reference: in `template <class T> struct Box
{ void set(T&& v); };` `T` is fixed by the class, so `set` takes an rvalue
reference.

## Exercise 5.1: `std::forward` without the type

**What you see:**

```
error: no matching function for call to 'forward'
note: candidate template ignored: couldn't infer template argument '_Tp'
```

**Why:** `std::forward` deliberately doesn't deduce its type: the information
it needs is in `T`, not in the argument (which is always an lvalue).

**Solution:**

```cpp
store.insert(store.begin(), std::forward<T>(item));
```

## Exercise 5.2: forwarding into `push_back`

**What you see:** a red `TODO` line `copies for add(store, Tracked("chorus")) = 1, expected 0`.

**Solution:**

```cpp
store.push_back(std::forward<T>(item));
```

Using `std::move(item)` instead would also give 0 copies for the rvalue, but
it would **move from the caller's `verse`** for the lvalue call. That's a nasty
bug, and the "verse.name() is unchanged" check catches it.

## Takeaways

- `T&&` with deduced `T` is a forwarding reference: it binds to anything.
- `std::forward<T>(x)` passes it on as the caller gave it.
- Never `std::move` a forwarding reference.

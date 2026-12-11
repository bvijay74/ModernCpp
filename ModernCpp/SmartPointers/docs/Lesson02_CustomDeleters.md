# Lesson 2 [C++11]: custom deleters

> Try the exercises in `lessons/L02_Cpp11_CustomDeleters.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Smart pointers manage anything with an "open" and a "close", not only `new`
and `delete`: files, sockets, database connections, handles from C libraries.
You supply a **deleter**, a function or lambda called instead of `delete`.

```cpp
std::unique_ptr<FILE, decltype(&std::fclose)> f(std::fopen("a.txt", "r"), &std::fclose);
std::shared_ptr<FILE> g(std::fopen("b.txt", "r"), &std::fclose);
```

| | `unique_ptr` | `shared_ptr` |
|---|---|---|
| Deleter is part of the type? | **yes**, the second template argument | no |
| Function-pointer deleter | must be passed to the constructor | passed to the constructor |
| Size | a stateless lambda adds nothing; a function pointer adds one pointer | always the same (the deleter lives in the control block) |
| Deleter called for a null pointer? | **no**: an empty `unique_ptr` never calls it | **yes**, if the `shared_ptr` was created from `nullptr` with a deleter, so the deleter must accept a null pointer |
| `get_deleter()` returns | a reference to the deleter | a pointer to the deleter, or `nullptr` if you ask for the wrong type |

Because the `shared_ptr` deleter isn't part of the type, a
`std::shared_ptr<Connection>` closed by `close_connection` and one freed with
plain `delete` can live in the same container.

## Exercise 2.1: a function-pointer deleter that was never given

`c` is a `unique_ptr` whose type says that its deleter is a function pointer.
It doesn't know yet which function to call.

**What you see:**

```
error: no matching constructor for initialization of
      'std::unique_ptr<Connection, decltype(&close_connection)>'
```

**Why:** the type says "the deleter is a function pointer", but not *which*
function. A default function pointer would be null, so the standard library
refuses the one-argument constructor.

<details>
<summary><b>Solution</b></summary>

```cpp
std::unique_ptr<Connection, decltype(&close_connection)> c(open_connection(1), &close_connection);
```

</details>

## Exercise 2.2: a lambda deleter

This `unique_ptr` uses a lambda as its deleter, but the lambda does nothing.
Make it close the connection.

**What you see:** a red `TODO` line `connections closed by the lambda deleter = 0, expected 1`.

<details>
<summary><b>Solution</b></summary>

```cpp
auto closer = [](Connection* c) {
    close_connection(c);
};
```

A lambda without captures is an empty object. `std::unique_ptr<Connection,
decltype(closer)>` stays the size of one pointer.

</details>

## Exercise 2.3: a deleter for `shared_ptr`

Two `shared_ptr`s share a connection, and the last one to go must close it.
The `shared_ptr` was created with the default deleter, which only calls
`delete`.

**What you see:** a red `TODO` line `connections closed by the last shared_ptr = 0, expected 1`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::shared_ptr<Connection> shared(open_connection(3), close_connection);
```

The deleter runs once, when the *last* owner (`second_owner` or `shared`) goes
away.

</details>

## Takeaways

- A deleter turns a smart pointer into a general resource guard.
- `unique_ptr`: the deleter is in the type; pass function pointers explicitly.
- `shared_ptr`: the deleter is a constructor argument, not part of the type.

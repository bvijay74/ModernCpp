# Lesson 6 [C++23]: `std::out_ptr` and `std::inout_ptr`

> Try the exercises in `lessons/L06_Cpp23_OutPtr.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

C libraries often create objects through an **output parameter**:

```cpp
int create_connection(int id, Connection** out);    // stores a new object in *out
int renew_connection(Connection** inout, int id);   // frees *inout, stores a new one
```

A smart pointer doesn't fit: `&conn` is a pointer to the smart pointer, not a
`Connection**`. Before C++23:

```cpp
Connection* raw = nullptr;
create_connection(7, &raw);
conn.reset(raw);              // easy to forget, or to do twice
```

C++23 (in `<memory>`) adds two adaptors:

| Adaptor | Passes to the function | Afterwards |
|---|---|---|
| `std::out_ptr(p)` | a `T**` to a temporary null pointer | `p.reset(result)` |
| `std::inout_ptr(p)` | a `T**` holding `p.release()` | `p.reset(result)` |

Both work with `unique_ptr` and (`out_ptr` only) `shared_ptr`, including
custom deleters. For a `shared_ptr`, `out_ptr` must be given the deleter:
`std::out_ptr(sp, close_connection)`.

The adaptor is a temporary object: it resets your smart pointer in its
destructor, at the end of the full expression (the `;`). So the smart pointer
is only updated after the C function returns - don't use it inside the same
expression. The function's own return value (an error code, say) is passed
through unchanged.

Compiler support: libstdc++ 14+ (GCC 14, and Clang using it) and recent MSVC.
libc++ 18 doesn't have it yet, so this lesson shows "Not available" there,
which includes macOS at the time of writing.

## Exercise 6.1: an output parameter

`create_connection()` is a C-style function that stores a new connection
through a `Connection**` parameter. The address of the smart pointer doesn't
fit that parameter.

**What you see:**

```
error: no matching function for call to 'create_connection'
note: candidate function not viable: no known conversion from 'ConnectionPtr *' to 'Connection **'
```

<details>
<summary><b>Solution</b></summary>

```cpp
create_connection(7, std::out_ptr(conn));
```

</details>

## Exercise 6.2: an in-out parameter

Replace the current connection with a new one (id 8) using
`renew_connection()`, which closes the connection it is given and stores a new
one in its place.

**What you see:** a red `TODO` line `conn->id after renew(conn) = 7, expected 8`.

<details>
<summary><b>Solution</b></summary>

```cpp
renew_connection(std::inout_ptr(conn), 8);
```

`out_ptr` would be wrong here: the function needs the current connection to
close it.

</details>

## Takeaways

- `std::out_ptr` for C functions that create an object through `T**`.
- `std::inout_ptr` for functions that replace the object they are given.

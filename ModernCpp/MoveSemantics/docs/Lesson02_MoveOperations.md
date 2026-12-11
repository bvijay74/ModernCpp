# Lesson 2 [C++11]: the move constructor and move assignment

> Try the exercises in `lessons/L02_Cpp11_MoveOperations.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

A class that owns a resource has up to five special members:

| Member | Signature | Job |
|---|---|---|
| destructor | `~T()` | release the resource |
| copy constructor | `T(const T&)` | new resource, copy the contents |
| copy assignment | `T& operator=(const T&)` | |
| **move constructor** | `T(T&&)` | **steal** the resource, leave the source empty |
| **move assignment** | `T& operator=(T&&)` | free your own, steal theirs |

Stealing a pointer costs the same whatever the size of the data. A
moved-from object must stay **valid**: it will still be destroyed, and may be
assigned a new value. Its value is otherwise unspecified (standard library
types say "valid but unspecified").

### When does the compiler write them for you?

The move operations are generated only if you declare **none** of: destructor,
copy constructor, copy assignment, move constructor, move assignment. Declare
any of them, even an empty destructor, and "moves" silently become copies.

- **Rule of zero** (preferred): declare none of the five; let members such as
  `std::vector`, `std::string`, `std::unique_ptr` manage resources.
- **Rule of five**: if you must write one (because the class manages a raw
  resource), write or `= default` all five.

## Exercise 2.1: the move constructor

`Buffer`'s move constructor allocates new memory and copies, just like the
copy constructor. Make it take over the other buffer's memory and leave the
source empty.

**What you see:** red `TODO` lines, e.g. `new allocations while moving = 1, expected 0`.

<details>
<summary><b>Solution</b></summary>

```cpp
Buffer(Buffer&& other) noexcept : data_(other.data_), size_(other.size_)
{
    other.data_ = nullptr;
    other.size_ = 0;
}
```

The destructor checks `if (data_)`, so the empty source is destroyed safely.
`noexcept` matters for `std::vector`, see lesson 4. (C++14's `std::exchange`
makes this shorter, see lesson 6.)

</details>

## Exercise 2.2: move assignment

The move assignment operator copies too. Make it free the current memory, take
over the other buffer's, and survive `c = std::move(c)`.

**What you see:** red `TODO` lines, e.g. `buffers alive (c's old one freed) = 2, expected 1`.

<details>
<summary><b>Solution</b></summary>

```cpp
Buffer& operator=(Buffer&& other) noexcept
{
    if (this != &other) {
        if (data_) {
            delete[] data_;
            ++Heap::frees();
        }
        data_ = other.data_;
        size_ = other.size_;
        other.data_ = nullptr;
        other.size_ = 0;
    }
    return *this;
}
```

Without the self-assignment check, `c = std::move(c)` would delete `c`'s own
memory and then keep a dangling pointer to it.

An alternative is copy-and-swap: `Buffer& operator=(Buffer other) { swap(other); return *this; }`
handles copy and move assignment in one function. It has to *replace* both
assignment operators, though: left next to `operator=(const Buffer&)`, every
lvalue assignment (`c = other`) is ambiguous between the two and the lesson
stops compiling.

</details>

## Exercise 2.3: the rule of zero

Moving a `Player` copies its `badge` member instead of moving it. The class
has an empty destructor that it doesn't need.

**What you see:** red `TODO` lines, e.g. `copies when moving a Player = 1, expected 0`.

**Why:** `~Player() {}` is a user-declared destructor, so `Player` gets no move
constructor. `std::move(p)` then matches the copy constructor, which copies
`badge`.

<details>
<summary><b>Solution</b></summary>

Delete the destructor. Player doesn't manage any resource itself.
(Or, if a destructor is really needed, add `Player(Player&&) = default;` and the
rest of the five.)

</details>

## Takeaways

- A move constructor steals the resource and leaves the source empty but valid.
- Move assignment must free the old resource and survive self-assignment.
- Any user-declared destructor or copy operation switches off the generated
  moves. Prefer the rule of zero.

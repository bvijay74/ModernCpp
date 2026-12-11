# Lesson 4 [C++11]: `std::weak_ptr` and `enable_shared_from_this`

> Try the exercises in `lessons/L04_Cpp11_WeakPtr.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### `std::weak_ptr`: observe without owning

A `weak_ptr` refers to an object owned by `shared_ptr`s but doesn't count as
an owner. To use the object you `lock()` it, which gives a `shared_ptr` that
is empty if the object is already gone:

```cpp
std::weak_ptr<Song> w = song;
if (std::shared_ptr<Song> s = w.lock())
    play(*s);           // s keeps it alive while we use it
else
    skip();             // already destroyed
```

`w.expired()` tests without locking. Don't use it before `lock()`: the object
may disappear between the two calls.

| Member | Returns |
|---|---|
| `w.lock()` | a `shared_ptr` owning the object, or an **empty** `shared_ptr` if it is gone |
| `w.expired()` | `true` if the object has been destroyed (`use_count() == 0`) |
| `w.use_count()` | the number of `shared_ptr` owners; `weak_ptr`s don't count |
| `std::shared_ptr<T>(w)` | like `lock()`, but **throws** `std::bad_weak_ptr` if the object is gone |

A `weak_ptr` keeps the *control block* alive, not the object. With
`std::make_shared`, the object and the control block share one allocation,
so the object's memory is only released when the last `weak_ptr` is gone too
(its destructor still runs on time). For very large objects watched by
long-lived `weak_ptr`s, create the `shared_ptr` with `new` instead.

### Breaking cycles

Reference counting has one weakness. If A owns B and B owns A, both counts
stay at 1 forever and **both leak**. Typical cases are parent ↔ child, and two
objects that observe each other. The fix is to make one direction weak.
Usually the "back" pointer (child → parent) is the one that doesn't own.

### `enable_shared_from_this`

Sometimes an object managed by `shared_ptr` must hand out a `shared_ptr` to
itself, e.g. to register itself somewhere. `std::shared_ptr<T>(this)` is a
serious bug: it creates a *second* control block, and the object is deleted
twice. Instead:

```cpp
struct Player : std::enable_shared_from_this<Player> {
    void join(Team& team) { team.members.push_back(shared_from_this()); }
};
```

`shared_from_this()` only works when the object is already owned by a
`shared_ptr` (since C++17 it throws `std::bad_weak_ptr` otherwise).

## Exercise 4.1: a parent ↔ child cycle

A parent node owns its child, and the child points back to its parent.
`build_family()` leaks both nodes: fix `Node`.

**What you see:** a red `TODO` line `nodes leaked by build_family() = 2, expected 0`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::weak_ptr<Node> parent;
```

Now `root` has one owner (the local variable). When `build_family()` returns,
root is destroyed, its `children` vector goes with it, and then the child.

</details>

## Exercise 4.2: is it still there?

`describe()` receives a `weak_ptr`. It should return the object's name while
the object exists, and "gone" after it was destroyed.

**What you see:** red `TODO` lines, e.g. `describe(watched) after it was destroyed = "?", expected "gone"`.

<details>
<summary><b>Solution</b></summary>

```cpp
inline std::string describe(const std::weak_ptr<tut::Alive>& watched)
{
    if (std::shared_ptr<tut::Alive> p = watched.lock())
        return p->name();
    return "gone";
}
```

</details>

## Exercise 4.3: a shared_ptr to `this`

A `Player` owned by a `shared_ptr` joins a team, and the team must share
ownership of the player. `join()` needs a `shared_ptr` to the object it was
called on.

**What you see:** red `TODO` lines, e.g. `team.members.size() = 0, expected 1`.

<details>
<summary><b>Solution</b></summary>

```cpp
struct Player : std::enable_shared_from_this<Player> {
    ...
    void join(Team& team)
    {
        team.members.push_back(shared_from_this());
    }
```

</details>

## Takeaways

- `weak_ptr` watches; `lock()` turns it into a temporary owner.
- Cycles of `shared_ptr` leak: make the back-pointer a `weak_ptr`.
- Use `enable_shared_from_this` + `shared_from_this()`, never
  `shared_ptr<T>(this)`.

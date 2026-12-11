# Lesson 3 [C++11]: `std::shared_ptr`, shared ownership

> Try the exercises in `lessons/L03_Cpp11_SharedPtr.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Several `shared_ptr` can own the **same** object. They share a *control block*
that holds a reference count; the last owner to go away deletes the object.

```cpp
auto a = std::make_shared<Song>("Imagine");   // count 1
std::shared_ptr<Song> b = a;                  // count 2: copying adds an owner
a.reset();                                    // count 1: still alive
b.reset();                                    // count 0: deleted
```

- **`std::make_shared`** allocates the object and the control block in one go.
  It is faster than `std::shared_ptr<Song>(new Song(...))`, which needs two
  allocations.
- **unique → shared** is allowed: `std::shared_ptr<T> s = std::move(u);`.
  shared → unique is impossible: other owners might exist.
- **The cost of copying:** the count is updated atomically so that it is
  thread-safe, which makes copies noticeably slower than copying a raw pointer.
  Pass `const std::shared_ptr<T>&` (or just `T&`) to functions that only look
  at the object. Pass by value only when the function keeps a copy.
- Only the *count* is thread-safe, not the object it points to.
- `use_count()` returns the number of owners as a `long` (0 for an empty
  `shared_ptr`). In multithreaded code it is only a snapshot, since other
  threads may add or remove owners at any time: use it for testing and
  debugging, not for decisions. (`unique()`, which tested for 1, was removed
  in C++20.)
- `reset()` gives up this owner's share: the object is deleted only if it was
  the last owner. `reset(p)` then takes ownership of `p`.

## Exercise 3.1: from `unique_ptr` to `shared_ptr`

A song starts with one owner, a `unique_ptr`, and then becomes shared.
Initialising the `shared_ptr` from the `unique_ptr` variable doesn't compile.

**What you see:**

```
error: no viable conversion from 'std::unique_ptr<Song>' to 'std::shared_ptr<Song>'
```

**Why:** copying a `unique_ptr` is impossible. Ownership has to be *moved*
into the `shared_ptr`.

<details>
<summary><b>Solution</b></summary>

```cpp
std::shared_ptr<Song> ours = std::move(mine);
```

`mine` is empty afterwards. This is the usual pattern when a factory returns a
`unique_ptr` and the caller decides to share it.

</details>

## Exercise 3.2: two playlists, one song

Put the same song into two playlists, so that they share it. The test checks
the number of owners and when the song is destroyed.

**What you see:** red `TODO` lines, e.g. `song.use_count() = 1, expected 3`.

<details>
<summary><b>Solution</b></summary>

```cpp
road_trip.push_back(song);
workout.push_back(song);
```

Each `push_back` copies the `shared_ptr` (one more owner), not the `Song`. The
song survives until the last playlist lets go.

</details>

## Exercise 3.3: don't copy what you only look at

`owners_seen_by()` only reads the song, yet each call adds an owner while it
runs. Change the parameter so that it doesn't.

**What you see:** a red `TODO` line `owners_seen_by(song) with one owner = 2, expected 1`.

<details>
<summary><b>Solution</b></summary>

```cpp
inline int owners_seen_by(const std::shared_ptr<Song>& song)
```

</details>

## Takeaways

- `shared_ptr` = shared ownership through a reference count.
- Create with `std::make_shared`; a `unique_ptr` can be moved into a
  `shared_ptr`.
- Copying adds an owner and costs an atomic operation: pass by `const&` when
  you don't keep it.

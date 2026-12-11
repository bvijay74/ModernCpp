# Lesson 1 [C++11]: `std::array` and the unordered containers

> Try the exercises in `lessons/L01_Cpp11_ArrayUnorderedMap.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

### `std::array<T, N>`

A fixed-size array with the interface of a container. It costs the same as a
built-in `T[N]` (no heap, no extra size field), but:

| | `int a[3]` | `std::array<int, 3>` |
|---|---|---|
| knows its size | no (`sizeof` tricks) | `a.size()` |
| copy / assign / compare | no | `=`, `==`, `<` |
| decays to a pointer when passed | yes | no |
| checked access | no | `a.at(i)` throws `std::out_of_range` |

C++17 can deduce the type and size: `std::array a{3, 4, 5};`.

### The unordered containers

`std::unordered_map`, `unordered_set`, `unordered_multimap` and
`unordered_multiset` are **hash tables**: lookup, insertion and removal take
constant time on average. `std::map` and `std::set` are sorted trees:
logarithmic time, but iteration is in key order.

```cpp
std::unordered_map<std::string, int> counts;
++counts["apple"];          // operator[] inserts 0 first if the key is missing
counts.count("pear");       // how many elements have this key: 0 or 1 (multimap: any number)
counts.at("pear");          // the value; throws std::out_of_range if the key is missing
auto it = counts.find("pear");   // iterator to the {key, value} pair, or counts.end() if missing
if (it != counts.end()) ...      // it->first is the key, it->second the value
```

`operator[]` returns a reference to the value: the existing one, or a newly
inserted default value (0 for `int`). That is why `++counts[word]` works for
new and known words alike - and why reading with `[]` silently adds keys.

A key type needs `operator==` and a hash. `std::hash` exists for numbers,
pointers, `std::string` and other library types. For your own types, write a
hash function object and pass it as the third template argument, or
specialise `std::hash`.

## Exercise 1.1: an array without a size

`sides` is a `std::array` declared without its size. The size is part of the
array's type.

**What you see:**

```
error: too few template arguments for class template 'array'
```

<details>
<summary><b>Solution</b></summary>

```cpp
std::array<int, 3> sides = {3, 4, 5};
```

(Or, in C++17: `std::array sides{3, 4, 5};`.)

</details>

## Exercise 1.2: counting words

Count how often each word occurs in a sentence, in a `std::unordered_map` from
word to count. The loop that reads the words is already there.

**What you see:** red `TODO` lines, e.g. `counts["to"] = 0, expected 2`.

<details>
<summary><b>Solution</b></summary>

```cpp
++counts[word];
```

`counts[word]` creates the entry with value `0` the first time.

</details>

## Exercise 1.3: a key without a hash

The map uses the struct `Point` as its key. `Point` has `operator==`, and
there is a hash function object for it, but the map doesn't use that hash.

**What you see** (several errors; Clang with libstdc++):

```
error: call to implicitly-deleted default constructor of 'std::unordered_map<Point, std::string>'
error: static assertion failed ...: hash function must be invocable with an argument of key type
```

**Why:** `std::hash<Point>` doesn't exist, so the map can't hash its keys.

<details>
<summary><b>Solution</b></summary>

```cpp
std::unordered_map<Point, std::string, PointHash> board;
```

A good hash spreads similar keys over different buckets; multiplying one part
by a prime (here 31) before adding the next is a simple, common approach.

</details>

## Takeaways

- `std::array` is a zero-cost fixed-size container: prefer it to `T[N]`.
- `unordered_map`/`unordered_set` are hash tables: fast, unordered.
- Custom key types need `operator==` and a hash function object.

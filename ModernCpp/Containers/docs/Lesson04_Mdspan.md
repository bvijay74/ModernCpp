# Lesson 4 [C++23]: `std::mdspan`

> Try the exercises in `lessons/L04_Cpp23_Mdspan.h` first.
> This page explains the concept, then gives the solutions, hidden until you
> click **Solution**.

## The concept

Matrices, images and game boards are normally stored as one flat block of
memory, with the index computed by hand: `data[row * cols + col]`. That is
easy to get wrong, and the dimensions travel separately from the data.

`std::mdspan` (in `<mdspan>`) is a **non-owning, multi-dimensional view** of
such a block:

```cpp
std::vector<double> data(3 * 4);
std::mdspan grid(data.data(), 3, 4);   // 3 rows x 4 columns, sizes known at runtime
grid[1, 2] = 7.0;                      // row 1, column 2
grid.extent(0);                        // 3 (rows)
grid.extent(1);                        // 4 (columns)
grid.rank();                           // 2 dimensions
grid.size();                           // 12: the number of elements in the view
grid.data_handle();                    // the pointer it views: data.data()
```

`grid[i, j]` returns a reference to the element, so it can be read and
written. Like `std::vector::operator[]`, it does **no bounds checking**: an
index outside the extents is undefined behaviour.

- `grid[1, 2]` uses another C++23 feature: `operator[]` with **several
  arguments** (before C++23 a comma inside `[]` was the comma operator).
- Sizes can be fixed at compile time (`std::extents<std::size_t, 3, 4>`) or
  dynamic (`std::dextents<std::size_t, 2>`).
- Layouts other than row-major (`std::layout_left` for column-major,
  `std::layout_stride`) change how indices map to memory without changing
  the code that uses the view.
- Like `std::span` (C++20, one dimension) it never owns or copies: pass it by
  value.

### Also in C++23: `flat_map` and `flat_set`

Sorted associative containers stored in contiguous vectors: faster lookup and
iteration than `std::map`, slower insertion. Library support is still
arriving, so the tutorial doesn't use them yet.

### Compiler support

`mdspan`: libc++ 17+ (Clang, macOS), recent MSVC (Visual Studio 2022 17.9+)
and libstdc++ 15+ (GCC 15). On older libraries this lesson shows "Not
available".

## Exercise 4.1: one subscript, two indices

Read the element in row 1, column 2 of a 3 × 4 `mdspan`. Indexing it like a
nested array doesn't compile.

**What you see:**

```
error: no viable overloaded operator[] for type 'Grid'
```

**Why:** `grid[1]` is not a row; `mdspan` has no one-index subscript for a
2-D view.

<details>
<summary><b>Solution</b></summary>

```cpp
return grid[1, 2];
```

</details>

## Exercise 4.2: summing a row

`row_sum()` should add up the elements of row `r`. The number of columns is
`grid.extent(1)`.

**What you see:** red `TODO` lines, e.g. `row_sum(grid, 1) = 0.0, expected 15.0`.

<details>
<summary><b>Solution</b></summary>

```cpp
double sum = 0.0;
for (std::size_t c = 0; c < grid.extent(1); ++c)
    sum += grid[r, c];
return sum;
```

</details>

## Takeaways

- `mdspan` puts dimensions and index arithmetic on top of flat data.
- `grid[i, j]` is C++23's multidimensional subscript.
- It is a view: cheap to pass by value, never owns the data.

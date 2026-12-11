# Lesson 10 [C++11]: capstone, moving big data instead of copying it

> Try the exercises in `lessons/L10_Capstone.h` first.
> This page explains the ideas, then gives the solutions, hidden until you
> click **Solution**.

## The idea

How can a program *see* that something was moved rather than copied? A moved
`std::vector` keeps its memory block, so `data()` returns the same pointer. A
copy gets a new block. Each part checks that pointer.

The three parts are independent and use lessons 2-4.

## 10.1 Music: an audio processing chain

Audio is a long list of samples (48,000 a second here). Each stage, `amplify`
and `clip`, takes the samples **by value**, changes them and returns them.
With an rvalue argument, the same memory block flows through the whole chain:
no copy at any stage. Returning a by-value parameter moves it automatically.

**Your task:** `master()` passes the named `recording` to the chain, so the
first stage receives a copy. Hand the recording over without copying it. The
test checks that the output still uses the recording's original memory.

<details>
<summary><b>Solution</b></summary>

```cpp
inline Samples master(Samples& recording)
{
    return clip(amplify(std::move(recording), 4.0f), 1.0f);
}
```

`recording` is moved-from afterwards. That's fine here: the caller doesn't
need it, and the `&` in the signature tells the caller their vector will be
consumed. (Taking `Samples recording` by value would make that even clearer.)

</details>

## 10.2 Games: trading an item

Each player owns items through `std::unique_ptr<Item>`. Trading transfers
ownership: the `Item` object itself stays where it is in memory, only the
pointer changes hands.

**Your task:** Write `give()`: move the item at `index` from one inventory to
the end of the other, and remove the empty slot it leaves. The test checks
both sizes, and that the receiving player holds the same `Item` object.

<details>
<summary><b>Solution</b></summary>

```cpp
inline void give(Inventory& from, Inventory& to, std::size_t index)
{
    to.push_back(std::move(from[index]));
    from.erase(from.begin() + static_cast<std::ptrdiff_t>(index));
}
```

After the `std::move`, `from[index]` is an empty `unique_ptr`, so `erase`
removes the empty slot.

</details>

## 10.3 Mathematics: swapping two matrices

The textbook swap with a temporary copies all 3 × 10,000 numbers. With moves
only three pointers change hands, whatever the matrix size.

**Your task:** Rewrite `swap_matrices()` so that the two matrices exchange
their data without copying any numbers. The test checks that each matrix now
owns the other's memory block.

<details>
<summary><b>Solution</b></summary>

```cpp
inline void swap_matrices(Matrix& a, Matrix& b)
{
    Matrix tmp = std::move(a);
    a = std::move(b);
    b = std::move(tmp);
}
```

That is exactly what `std::swap` does since C++11, so `std::swap(a, b);`
works too.

</details>

## Ideas to extend it

- Add a `normalise` stage and check the pointer again.
- Give `Matrix` a hand-written copy constructor that counts copies; check
  that `std::swap` never calls it.
- Make `Inventory` a class whose `take(index)` returns `std::unique_ptr<Item>`.

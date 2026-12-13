# Lesson 7 [C++20]: capstone, classes that say what they mean

> Try the exercises in `lessons/L07_Capstone.h` first.
> This page explains the ideas, then gives the solutions, hidden until you
> click **Solution**.

## The idea

Each modern class feature turns a convention into something the compiler
checks:

| Instead of | Write |
|---|---|
| hoping a signature matches | `override` |
| `int` codes for kinds of things | `enum class` |
| six hand-written comparison operators | `auto operator<=>(...) const = default;` |
| a "do not call" comment | `= delete` |

## 7.1 Sports: points for a win

In most sports in this league a win is worth 2 points; in football it is
worth 3. The season is a vector of `std::unique_ptr<Sport>`, and each sport is
asked through the base class.

**Your task:** Give `Football` an override of `points_for_win()` that returns
3. The test adds up two football wins and one basketball win: 8 points.

<details>
<summary><b>Solution</b></summary>

```cpp
struct Football : Sport {
    int points_for_win() const override { return 3; }
};
```

Without `const`, it would silently not override, and `override` would catch
that.

</details>

## 7.2 Music: sorting notes

A note is an octave plus a semitone within it (0 = C … 11 = B). The members are
declared in that order: octave first.

**Your task:** Replace the hand-written `operator<`, which only compares
semitones, with a defaulted `<=>`, so that `std::sort` orders the melody by
octave, then semitone. The test checks the lowest note (octave 4, semitone 4)
and the highest (octave 5, semitone 2).

<details>
<summary><b>Solution</b></summary>

```cpp
auto operator<=>(const Note&) const = default;
```

The member order *is* the comparison order, so a defaulted `<=>` is exactly
right. It also gives notes `==`.

</details>

## 7.3 Economics: one currency

Prices carry their currency as an `enum class Currency`. Adding cents across
currencies would be meaningless.

**Your task:** Complete `total_in()`: return the sum of the prices in the
given currency, skipping all others. The test basket has two prices in EUR
(1550 cents in total) and none in INR.

<details>
<summary><b>Solution</b></summary>

```cpp
long sum = 0;
for (const Price& p : prices)
    if (p.currency == currency)
        sum += p.cents;
return sum;
```

Comparing two `Currency` values works; comparing a `Currency` with an `int`
would not compile, and that is the point of `enum class`.

</details>

## Ideas to extend it

- Make `Sport::points_for_win()` pure virtual (`= 0`) and give every sport its
  own value.
- Give `Note` a `name()` using a `switch` with `using enum`.
- Add a `Money` type with an `operator+` that is `= delete`d for different
  currencies at compile time (a `Money<Currency::EUR>` template).

# Lesson 5 [C++17]: capstone, choosing the container

> Try the exercises in `lessons/L05_Capstone.h` first.
> This page explains the ideas, then gives the solutions, hidden until you
> click **Solution**.

## The idea

| Need | Container |
|---|---|
| look up by key, order doesn't matter | `std::unordered_map` / `unordered_set` |
| look up by key, iterate in sorted order | `std::map` / `std::set` |
| a sequence, index access, best cache use | `std::vector` (sort when you need order) |
| fixed size known at compile time | `std::array` |

## 5.1 Games: an inventory

An inventory maps each item name to how many of it the player carries. The
order doesn't matter, so an `unordered_map` fits.

**Your task:** Complete `Inventory::use()`: if the player has the item, take
one away and return `true`, removing the item once its count reaches 0. If the
player doesn't have it, return `false` - without adding it.

<details>
<summary><b>Solution</b></summary>

```cpp
bool use(const std::string& item)
{
    auto it = items_.find(item);
    if (it == items_.end())
        return false;
    if (--it->second == 0)
        items_.erase(it);
    return true;
}
```

`find` instead of `items_[item]`: `operator[]` would *add* an item the player
doesn't have. Erasing through the iterator avoids a second lookup.

</details>

## 5.2 Sports: the top three

An `unordered_map` has no order. Copy its pairs into a vector and sort that.

**Your task:** Complete `top_three()`: return the names of the three players
with the most points, best first.

<details>
<summary><b>Solution</b></summary>

```cpp
std::vector<std::pair<std::string, int>> ranked(points.begin(), points.end());
std::sort(ranked.begin(), ranked.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
std::vector<std::string> names;
for (std::size_t i = 0; i < ranked.size() && i < 3; ++i)
    names.push_back(ranked[i].first);
return names;
```

With many players, `std::partial_sort` (sort only the first three) is
cheaper.

</details>

## 5.3 Mathematics: sparse vectors

A vector with a million positions but only a few non-zero values is stored as
`index → value`. The dot product only needs indices present in both.

**Your task:** Complete `dot()`: return the sum of `a[i] * b[i]` over the
indices that are present in both sparse vectors.

<details>
<summary><b>Solution</b></summary>

```cpp
double sum = 0.0;
for (const auto& [i, x] : a) {
    auto it = b.find(i);
    if (it != b.end())
        sum += x * it->second;
}
return sum;
```

Iterating over the smaller of the two maps makes it faster still.

</details>

## Ideas to extend it

- Give the inventory a `std::map` so it can list items alphabetically.
- Break ties in the leaderboard by name.
- Add `sparse + sparse`, and erase entries that become 0 with
  `std::erase_if` (C++20).

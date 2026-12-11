# Lesson 7 [C++14]: capstone, who owns what?

> Try the exercises in `lessons/L07_Capstone.h` first.
> This page explains the ideas, then gives the solutions, hidden until you
> click **Solution**.

## The idea

Choosing a smart pointer means answering one question: **who owns this
object?**

| Relationship | Use |
|---|---|
| exactly one owner | `std::unique_ptr` |
| several owners, the last one cleans up | `std::shared_ptr` |
| watches, but must not keep it alive | `std::weak_ptr` |
| watches, and the object surely outlives the watcher | a reference or a raw pointer |

## 7.1 Games: a homing missile

The world owns its enemies (`shared_ptr`). A missile flying towards one must
not keep it alive: if the enemy is destroyed first, the missile loses its
target.

**Your task:** Complete `Missile::update()`: if the target still exists,
reduce its health by 50 and return "hit <name>"; if it is gone, return "target
lost".

<details>
<summary><b>Solution</b></summary>

```cpp
std::string update()
{
    if (std::shared_ptr<Enemy> target = target_.lock()) {
        target->health -= 50;
        return "hit " + target->name;
    }
    return "target lost";
}
```

</details>

## 7.2 Games: taking the loot

The enemy owns its loot exclusively (`unique_ptr`). Defeating it transfers
ownership to the player's inventory.

**Your task:** Complete `take_loot()`: hand the enemy's loot over to the
caller, leaving the enemy without it.

<details>
<summary><b>Solution</b></summary>

```cpp
return std::move(enemy.loot);
```

A member isn't moved automatically on `return`, so `std::move` is required.
`enemy.loot` is empty afterwards.

</details>

## 7.3 Music: a sample cache

Several tracks may use the same audio sample; loading it is slow. The cache
holds `weak_ptr`s: it can hand out a sample that is in use, but it never keeps
an unused sample in memory.

**Your task:** Complete `SampleCache::get()`: return the sample that is
already loaded while some track still uses it, and load it again only after it
has been freed. The test counts how often the sample is loaded.

<details>
<summary><b>Solution</b></summary>

```cpp
std::shared_ptr<Sample> get(const std::string& name)
{
    if (std::shared_ptr<Sample> sample = cache_[name].lock())
        return sample;
    return load(name);
}
```

The same pattern appears in texture caches, font caches and connection pools.

</details>

## Ideas to extend it

- Let the world remove enemies whose health dropped to 0, and check that the
  missile reports "target lost".
- Make the cache remove expired entries from the map (`std::erase_if` in
  C++20).

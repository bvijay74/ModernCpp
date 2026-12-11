// =============================================================================
// LESSON 7 [C++14]  capstone: who owns what?
// =============================================================================
// Choosing the right smart pointer is choosing who OWNS an object:
//   exactly one owner        std::unique_ptr
//   several owners           std::shared_ptr
//   just watching            std::weak_ptr (or a plain reference/pointer when
//                            the object is guaranteed to outlive the watcher)
//
//   7.1  Games  a homing missile watches its target - it doesn't own it
//   7.2  Games  a defeated enemy hands its loot to the player
//   7.3  Music  a sample cache that keeps samples only while someone uses them
//
// YOUR TASKS: complete all three.
//
// Explanations and solutions: docs/Lesson07_Capstone.md
// =============================================================================
#pragma once

#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "../Tutorial.h"

namespace l07 {

struct Item {
    std::string name;
};

struct Enemy {
    std::string name;
    int health;
    std::unique_ptr<Item> loot;   // the enemy owns its loot
};

// -----------------------------------------------------------------------------
// EXERCISE 7.1  [complete the code]  Games: a homing missile
// -----------------------------------------------------------------------------
// The world owns the enemies. A missile only watches its target.
// update(): if the target still exists, reduce its health by 50 and return
// "hit <name>"; if it is gone, return "target lost".
class Missile {
public:
    explicit Missile(std::weak_ptr<Enemy> target) : target_(std::move(target)) {}

    std::string update()
    {
        return "?";   // TODO
    }

private:
    std::weak_ptr<Enemy> target_;
};

// -----------------------------------------------------------------------------
// EXERCISE 7.2  [complete the code]  Games: taking the loot
// -----------------------------------------------------------------------------
// Hand the enemy's loot over to the caller. Afterwards the enemy has none.
inline std::unique_ptr<Item> take_loot(Enemy& enemy)
{
    (void)enemy;
    return nullptr;   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 7.3  [complete the code]  Music: a sample cache
// -----------------------------------------------------------------------------
// Loading an audio sample is slow. get() should return the sample that is
// already loaded - as long as some track still uses it. The cache itself must
// not keep samples alive (that is why it stores weak_ptr).
struct Sample {
    std::string name;
    std::vector<float> data;
};

class SampleCache {
public:
    std::shared_ptr<Sample> get(const std::string& name)
    {
        // TODO: return the cached sample if it still exists
        return load(name);
    }

    int loads() const { return loads_; }

private:
    std::shared_ptr<Sample> load(const std::string& name)
    {
        ++loads_;
        std::shared_ptr<Sample> sample = std::make_shared<Sample>(Sample{name, std::vector<float>(48000, 0.0f)});
        cache_[name] = sample;
        return sample;
    }

    std::map<std::string, std::weak_ptr<Sample>> cache_;
    int loads_ = 0;
};

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(7, 14, "capstone: who owns what?");

    tut::exercise("7.1", "Games: a homing missile");
    {
        std::vector<std::shared_ptr<Enemy>> world;
        world.push_back(std::make_shared<Enemy>(Enemy{"Goblin", 80, nullptr}));
        Missile missile(world[0]);
        bool ok = tut::check("first update()", missile.update(), "hit Goblin");
        ok = tut::check("goblin health", world[0]->health, 30) && ok;
        world.clear();   // the goblin is removed from the world
        ok = tut::check("update() after the goblin is gone", missile.update(), "target lost") && ok;
        if (!ok)
            tut::hint("if (std::shared_ptr<Enemy> t = target_.lock()) { t->health -= 50; return \"hit \" + t->name; } return \"target lost\";");
    }

    tut::exercise("7.2", "Games: taking the loot");
    {
        Enemy dragon{"Dragon", 0, std::make_unique<Item>(Item{"Gold"})};
        std::vector<std::unique_ptr<Item>> inventory;
        inventory.push_back(take_loot(dragon));
        bool ok = tut::check("inventory[0]", inventory[0] ? inventory[0]->name : std::string("nothing"), "Gold");
        ok = tut::check("dragon.loot afterwards", dragon.loot ? "still there" : "empty", "empty") && ok;
        if (!ok)
            tut::hint("return std::move(enemy.loot);");
    }

    tut::exercise("7.3", "Music: a sample cache");
    {
        SampleCache cache;
        bool ok;
        {
            std::shared_ptr<Sample> drums = cache.get("kick");
            std::shared_ptr<Sample> bass_line = cache.get("kick");
            ok = tut::check("both tracks share one sample", drums == bass_line ? "yes" : "no", "yes");
            ok = tut::check("loads for two get(\"kick\")", cache.loads(), 1) && ok;
        }   // no track uses "kick" any more: it is freed
        std::shared_ptr<Sample> again = cache.get("kick");
        ok = tut::check("loads after it was freed and requested again", cache.loads(), 2) && ok;
        if (!ok)
            tut::hint("if (std::shared_ptr<Sample> s = cache_[name].lock()) return s;");
    }

    return tut::lesson_end(7, lastLesson);
}

} // namespace l07

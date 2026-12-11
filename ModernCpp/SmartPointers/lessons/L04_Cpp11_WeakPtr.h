// =============================================================================
// LESSON 4 [C++11]  std::weak_ptr and enable_shared_from_this
// =============================================================================
// std::weak_ptr observes an object owned by shared_ptrs WITHOUT owning it:
// it doesn't keep the object alive.
//
//   std::weak_ptr<Song> w = shared;
//   if (std::shared_ptr<Song> s = w.lock())   // an owner for as long as you need it
//       play(*s);
//   else
//       ...                                   // the object is already gone
//
// Two classic uses:
//   * breaking CYCLES: if A owns B and B owns A, their counts never reach 0 and
//     both leak. Make one direction weak (a child pointing to its parent).
//   * caches and observers that must not keep things alive.
//
// enable_shared_from_this: an object managed by shared_ptr that needs a
// shared_ptr to ITSELF derives from std::enable_shared_from_this<T> and calls
// shared_from_this(). Never write std::shared_ptr<T>(this): that creates a
// second, unrelated count, and the object gets deleted twice.
//
// YOUR TASKS
//   4.1, 4.2, 4.3  complete the code
//
// Explanations and solutions: docs/Lesson04_WeakPtr.md
// =============================================================================
#pragma once

#include <memory>
#include <string>
#include <vector>

#include "../Alive.h"
#include "../Tutorial.h"

namespace l04 {

// -----------------------------------------------------------------------------
// EXERCISE 4.1  [complete the code]
// -----------------------------------------------------------------------------
// A parent owns its children, and each child points back to its parent.
// build_family() leaks both nodes: they own each other. Fix Node.
struct Node {
    explicit Node(const char* name) : tag(name) {}

    tut::Alive tag;
    std::shared_ptr<Node> parent;   // TODO: a child must not own its parent
    std::vector<std::shared_ptr<Node>> children;
};

inline void build_family()
{
    std::shared_ptr<Node> root = std::make_shared<Node>("root");
    std::shared_ptr<Node> child = std::make_shared<Node>("child");
    root->children.push_back(child);
    child->parent = root;
}

// -----------------------------------------------------------------------------
// EXERCISE 4.2  [complete the code]
// -----------------------------------------------------------------------------
// Return the object's name if it still exists, otherwise "gone".
inline std::string describe(const std::weak_ptr<tut::Alive>& watched)
{
    (void)watched;
    return "?";   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 4.3  [complete the code]
// -----------------------------------------------------------------------------
// A Player managed by shared_ptr joins a team: the team must share ownership
// of the player. join() needs a shared_ptr to `this`. Two changes: the base
// class, and the body of join().
struct Player;

struct Team {
    std::vector<std::shared_ptr<Player>> members;
};

struct Player /* TODO */ {
    explicit Player(const char* n) : name(n) {}

    void join(Team& team)
    {
        // TODO: add a shared_ptr to this player to team.members
        (void)team;
    }

    std::string name;
};

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(4, 11, "std::weak_ptr and enable_shared_from_this");

    tut::exercise("4.1", "complete the code");
    {
        const int before = tut::Alive::count();
        build_family();
        if (!tut::check("nodes leaked by build_family()", tut::Alive::count() - before, 0))
            tut::hint("std::weak_ptr<Node> parent;");
    }

    tut::exercise("4.2", "complete the code");
    {
        std::weak_ptr<tut::Alive> watched;
        bool ok = true;
        {
            std::shared_ptr<tut::Alive> ball = std::make_shared<tut::Alive>("ball");
            watched = ball;
            ok = tut::check("describe(watched) while the ball exists", describe(watched), "ball");
        }
        ok = tut::check("describe(watched) after it was destroyed", describe(watched), "gone") && ok;
        if (!ok)
            tut::hint("if (std::shared_ptr<tut::Alive> p = watched.lock()) return p->name(); return \"gone\";");
    }

    tut::exercise("4.3", "complete the code");
    {
        Team team;
        std::shared_ptr<Player> ana = std::make_shared<Player>("Ana");
        ana->join(team);
        bool ok = tut::check("team.members.size()", static_cast<int>(team.members.size()), 1);
        ok = tut::check("owners of ana (ana + team)", static_cast<int>(ana.use_count()), 2) && ok;
        if (!ok)
            tut::hint("struct Player : std::enable_shared_from_this<Player>  and  team.members.push_back(shared_from_this());");
    }

    return tut::lesson_end(4, lastLesson);
}

} // namespace l04

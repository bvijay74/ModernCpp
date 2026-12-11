// =============================================================================
// LESSON 2 [C++11]  the move constructor and move assignment
// =============================================================================
// A class that owns a resource (heap memory, a file, a socket) has
//   copy constructor   T(const T&)   make a second resource, copy the contents
//   move constructor   T(T&&)        STEAL the resource; leave the source empty
//   copy assignment    T& operator=(const T&)
//   move assignment    T& operator=(T&&)       free your own, steal theirs
//
// Stealing a pointer costs the same for 10 bytes or 10 megabytes.
// The moved-from object must stay valid (it will still be destroyed and may
// be assigned to), but its value is unspecified. Here: empty.
//
// RULE OF FIVE / RULE OF ZERO
// If you declare a destructor, copy or move operation yourself, the compiler
// stops generating the move operations: "moves" silently become copies.
// Best: declare none of them (rule of zero) and let members such as
// std::vector, std::string and std::unique_ptr do the work.
//
// YOUR TASKS
//   2.1, 2.2, 2.3  complete the code
//
// Explanations and solutions: docs/Lesson02_MoveOperations.md
// =============================================================================
#pragma once

#include <algorithm>
#include <cstddef>

#include "../Tracked.h"
#include "../Tutorial.h"

namespace l02 {

// Counts every new[] and delete[] of Buffer, so the lesson can see copies.
struct Heap {
    static int& allocations() { static int n = 0; return n; }
    static int& frees() { static int n = 0; return n; }
    static int live() { return allocations() - frees(); }
};

class Buffer {
public:
    explicit Buffer(std::size_t size) : data_(new int[size]()), size_(size) { ++Heap::allocations(); }

    ~Buffer()
    {
        if (data_) {
            delete[] data_;
            ++Heap::frees();
        }
    }

    Buffer(const Buffer& other) : data_(new int[other.size_]), size_(other.size_)
    {
        ++Heap::allocations();
        std::copy(other.data_, other.data_ + size_, data_);
    }

    Buffer& operator=(const Buffer& other)
    {
        if (this != &other) {
            Buffer copy(other);
            swap(copy);
        }
        return *this;
    }

    // -------------------------------------------------------------------------
    // EXERCISE 2.1  [complete the code]
    // -------------------------------------------------------------------------
    // This "move" constructor copies. Make it steal other's memory instead:
    // take other.data_ and other.size_, then leave other empty (nullptr, 0).
    Buffer(Buffer&& other) : data_(new int[other.size_]), size_(other.size_)
    {
        // TODO: steal instead of copying (and remove these two lines)
        ++Heap::allocations();
        std::copy(other.data_, other.data_ + size_, data_);
    }

    // -------------------------------------------------------------------------
    // EXERCISE 2.2  [complete the code]
    // -------------------------------------------------------------------------
    // Move assignment: free this object's memory, take other's, leave other
    // empty. Guard against self-assignment (a = std::move(a)).
    Buffer& operator=(Buffer&& other)
    {
        // TODO: replace this copy with a move
        return *this = static_cast<const Buffer&>(other);
    }

    std::size_t size() const { return size_; }
    const int* data() const { return data_; }

private:
    void swap(Buffer& other)
    {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
    }

    int* data_;
    std::size_t size_;
};

// -----------------------------------------------------------------------------
// EXERCISE 2.3  [complete the code]
// -----------------------------------------------------------------------------
// Player holds a tut::Tracked, which counts its copies and moves.
// Moving a Player should move its Tracked member, but it is copied: the empty
// destructor below stops the compiler from generating Player's move
// operations. Apply the rule of zero.
struct Player {
    explicit Player(const char* name) : badge(name) {}
    ~Player() {}   // TODO

    tut::Tracked badge;
};

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(2, 11, "the move constructor and move assignment");

    tut::exercise("2.1", "complete the code");
    {
        Buffer a(1000);
        const int* memory = a.data();
        const int before = Heap::allocations();
        Buffer b = std::move(a);
        bool ok = tut::check("new allocations while moving", Heap::allocations() - before, 0);
        ok = tut::check("b uses a's memory", b.data() == memory ? "yes" : "no", "yes") && ok;
        ok = tut::check("a.size() after the move", int(a.size()), 0) && ok;
        ok = tut::check("b.size()", int(b.size()), 1000) && ok;
        if (!ok)
            tut::hint("Buffer(Buffer&& other) : data_(other.data_), size_(other.size_) { other.data_ = nullptr; other.size_ = 0; }");
    }

    tut::exercise("2.2", "complete the code");
    {
        Buffer a(500);
        Buffer c(20);
        const int* memory = a.data();
        const int before = Heap::allocations();
        c = std::move(a);
        bool ok = tut::check("new allocations while move-assigning", Heap::allocations() - before, 0);
        ok = tut::check("c uses a's memory", c.data() == memory ? "yes" : "no", "yes") && ok;
        ok = tut::check("a.size() after the move", int(a.size()), 0) && ok;
        ok = tut::check("buffers alive (c's old one freed)", Heap::live(), 1) && ok;
        Buffer& same = c;
        c = std::move(same);   // self-move must not destroy c
        ok = tut::check("c.size() after c = std::move(c)", int(c.size()), 500) && ok;
        if (!ok)
            tut::hint("if (this != &other) { delete[] data_ (and count the free); take other's; empty other; }");
    }

    tut::exercise("2.3", "complete the code");
    {
        Player p("ada");
        tut::Tracked::reset();
        Player q = std::move(p);
        bool ok = tut::check("copies when moving a Player", tut::Tracked::copies(), 0);
        ok = tut::check("moves when moving a Player", tut::Tracked::moves(), 1) && ok;
        if (!ok)
            tut::hint("delete the destructor - Player needs none (or add Player(Player&&) = default;)");
    }

    return tut::lesson_end(2, lastLesson);
}

} // namespace l02

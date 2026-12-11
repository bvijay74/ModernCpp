// =============================================================================
// LESSON 3 [C++11]  std::shared_ptr: shared ownership
// =============================================================================
// Several shared_ptr can own the SAME object. They share a control block
// with a reference count; the last owner to go away deletes the object.
//
//   auto a = std::make_shared<Song>("Imagine");   // count 1 (preferred way)
//   std::shared_ptr<Song> b = a;                  // count 2
//   a.reset();                                    // count 1 - still alive
//   b.reset();                                    // count 0 - deleted
//   a.use_count()                                 // the current count
//
// make_shared allocates the object and the control block together (one
// allocation instead of two).
// A unique_ptr can hand its object over to a shared_ptr (move it); the other
// way round is impossible - once shared, always shared.
// Copying a shared_ptr updates the count atomically (thread-safe), which
// costs time: pass `const std::shared_ptr<T>&` when you don't keep a copy.
//
// YOUR TASKS
//   3.1       fix the compile error
//   3.2, 3.3  complete the code
//
// Explanations and solutions: docs/Lesson03_SharedPtr.md
// =============================================================================
#pragma once

#include <memory>
#include <vector>

#include "../Alive.h"
#include "../Tutorial.h"

namespace l03 {

struct Song {
    explicit Song(const char* title) : tag(title) {}
    tut::Alive tag;
};

using Playlist = std::vector<std::shared_ptr<Song>>;

// -----------------------------------------------------------------------------
// EXERCISE 3.1  [fix the compile error]
// -----------------------------------------------------------------------------
// The song starts with one owner (a unique_ptr), then becomes shared.
// Fix the initialisation of ours.
int exercise_3_1()
{
    std::unique_ptr<Song> mine(new Song("Imagine"));
    std::shared_ptr<Song> ours = mine;
    return static_cast<int>(ours.use_count());
}

// -----------------------------------------------------------------------------
// EXERCISE 3.2  [complete the code]
// -----------------------------------------------------------------------------
// Put the same song into both playlists - shared, not copied.
inline void add_to_both(const std::shared_ptr<Song>& song, Playlist& road_trip, Playlist& workout)
{
    // TODO: add song to both playlists
    (void)song;
    (void)road_trip;
    (void)workout;
}

// -----------------------------------------------------------------------------
// EXERCISE 3.3  [complete the code]
// -----------------------------------------------------------------------------
// owners_seen_by() only looks at the song; it doesn't keep it. Yet each call
// copies the shared_ptr (an extra owner while it runs). Change the parameter
// so it doesn't.
inline int owners_seen_by(std::shared_ptr<Song> song)   // TODO
{
    return static_cast<int>(song.use_count());
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(3, 11, "std::shared_ptr: shared ownership");

    tut::exercise("3.1", "fix the compile error");
    tut::fixed("the unique_ptr handed its song over: owners = " + tut::str(exercise_3_1()));

    tut::exercise("3.2", "complete the code");
    {
        const int before = tut::Alive::count();
        Playlist road_trip;
        Playlist workout;
        std::shared_ptr<Song> song = std::make_shared<Song>("Hey Jude");
        add_to_both(song, road_trip, workout);
        bool ok = tut::check("song.use_count()", static_cast<int>(song.use_count()), 3);
        song.reset();
        road_trip.clear();
        ok = tut::check("songs alive while workout still has it", tut::Alive::count() - before, 1) && ok;
        workout.clear();
        ok = tut::check("songs alive after every owner let go", tut::Alive::count() - before, 0) && ok;
        if (!ok)
            tut::hint("road_trip.push_back(song); workout.push_back(song);");
    }

    tut::exercise("3.3", "complete the code");
    {
        std::shared_ptr<Song> song = std::make_shared<Song>("Yesterday");
        if (!tut::check("owners_seen_by(song) with one owner", owners_seen_by(song), 1))
            tut::hint("take const std::shared_ptr<Song>& - a reference doesn't add an owner");
    }

    return tut::lesson_end(3, lastLesson);
}

} // namespace l03

// =============================================================================
// LESSON 2 [C++11]  custom deleters: more than memory
// =============================================================================
// Smart pointers can manage any resource that has an "open" and a "close":
// a file (fopen/fclose), a socket, a database connection, a C library handle.
// Give them a DELETER - a function or lambda that is called instead of
// `delete`:
//
//   std::unique_ptr<FILE, decltype(&std::fclose)> f(std::fopen("a.txt", "r"), &std::fclose);
//   std::shared_ptr<FILE> g(std::fopen("b.txt", "r"), &std::fclose);
//
// unique_ptr: the deleter is part of the TYPE (second template argument).
//             A function-pointer deleter must be passed to the constructor.
//             A stateless lambda costs no extra space.
// shared_ptr: the deleter is NOT part of the type; pass it to the
//             constructor. All shared_ptr<FILE> have the same type, whatever
//             their deleter.
//
// YOUR TASKS
//   2.1       fix the compile error
//   2.2, 2.3  complete the code
//
// Explanations and solutions: docs/Lesson02_CustomDeleters.md
// =============================================================================
#pragma once

#include <memory>

#include "../Tutorial.h"

namespace l02 {

// A small C-style API: open a connection, and close it when done.
struct Connection {
    int id;
};

inline int& closed()   // how many connections were closed
{
    static int n = 0;
    return n;
}

inline Connection* open_connection(int id) { return new Connection{id}; }

inline void close_connection(Connection* c)
{
    if (c) {
        ++closed();
        delete c;
    }
}

// -----------------------------------------------------------------------------
// EXERCISE 2.1  [fix the compile error]
// -----------------------------------------------------------------------------
// c should call close_connection() when it goes out of scope. Its type says
// so, but the unique_ptr doesn't know WHICH function to call.
// Fix the initialisation of c.
int exercise_2_1()
{
    closed() = 0;
    {
        std::unique_ptr<Connection, decltype(&close_connection)> c(open_connection(1));
    }
    return closed();
}

// -----------------------------------------------------------------------------
// EXERCISE 2.2  [complete the code]
// -----------------------------------------------------------------------------
// The lambda deleter must close the connection.
int exercise_2_2()
{
    closed() = 0;
    auto closer = [](Connection* c) {
        // TODO: close the connection
        (void)c;
    };
    {
        std::unique_ptr<Connection, decltype(closer)> c(open_connection(2), closer);
    }
    return closed();
}

// -----------------------------------------------------------------------------
// EXERCISE 2.3  [complete the code]
// -----------------------------------------------------------------------------
// The connection is shared by two owners. The last one must close it - but
// this shared_ptr uses the default deleter (plain delete). Give it the right
// deleter. Note that the type of shared stays std::shared_ptr<Connection>.
int exercise_2_3()
{
    closed() = 0;
    {
        std::shared_ptr<Connection> shared(open_connection(3));   // TODO
        std::shared_ptr<Connection> second_owner = shared;
    }
    return closed();
}

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
    tut::lesson_start(2, 11, "custom deleters: more than memory");

    tut::exercise("2.1", "fix the compile error");
    bool ok = tut::check("connections closed by the unique_ptr", exercise_2_1(), 1);
    if (!ok)
        tut::hint("pass the deleter as the second constructor argument");

    tut::exercise("2.2", "complete the code");
    if (!tut::check("connections closed by the lambda deleter", exercise_2_2(), 1))
        tut::hint("close_connection(c);");

    tut::exercise("2.3", "complete the code");
    if (!tut::check("connections closed by the last shared_ptr", exercise_2_3(), 1))
        tut::hint("std::shared_ptr<Connection> shared(open_connection(3), close_connection);");

    return tut::lesson_end(2, lastLesson);
}

} // namespace l02

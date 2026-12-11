// =============================================================================
// LESSON 6 [C++23]  std::out_ptr and std::inout_ptr: smart pointers meet C APIs
// =============================================================================
// Many C libraries return a new object through an output parameter:
//     int create_connection(int id, Connection** out);
// A smart pointer can't be passed there directly: &ptr is a pointer to the
// smart pointer, not a Connection**. Before C++23 you needed a temporary raw
// pointer and a reset() afterwards - easy to get wrong.
//
//   create_connection(7, std::out_ptr(conn));
//       out_ptr gives the function a Connection** and, afterwards, resets conn
//       with whatever the function stored there.
//   renew_connection(std::inout_ptr(conn), 8);
//       inout_ptr also passes the CURRENT pointer in, for APIs that free the
//       old object and store a new one (realloc-style).
//
// YOUR TASKS
//   6.1  fix the compile error
//   6.2  complete the code
//
// Explanations and solutions: docs/Lesson06_OutPtr.md
// =============================================================================
#pragma once

#include <memory>

#include "../Tutorial.h"

#if defined(__cpp_lib_out_ptr) && __cpp_lib_out_ptr >= 202106L
#define L06_AVAILABLE 1
#else
#define L06_AVAILABLE 0
#endif

namespace l06 {

#if L06_AVAILABLE

// A C-style API that hands out connections through Connection** parameters.
struct Connection {
    int id;
};

inline void close_connection(Connection* c) { delete c; }

inline int create_connection(int id, Connection** out)
{
    *out = new Connection{id};
    return 0;   // 0 = success, as C APIs like to say
}

inline int renew_connection(Connection** inout, int new_id)   // closes the old one
{
    close_connection(*inout);
    *inout = new Connection{new_id};
    return 0;
}

using ConnectionPtr = std::unique_ptr<Connection, decltype(&close_connection)>;

// -----------------------------------------------------------------------------
// EXERCISE 6.1  [fix the compile error]
// -----------------------------------------------------------------------------
// create_connection() should store the new connection in conn.
// Fix the second argument.
inline int exercise_6_1()
{
    ConnectionPtr conn(nullptr, &close_connection);
    create_connection(7, &conn);
    return conn ? conn->id : -1;
}

// -----------------------------------------------------------------------------
// EXERCISE 6.2  [complete the code]
// -----------------------------------------------------------------------------
// Replace the connection with a new one, id 8, using renew_connection().
inline void renew(ConnectionPtr& conn)
{
    // TODO: call renew_connection(..., 8)
    (void)conn;
}

#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
#if L06_AVAILABLE
    tut::lesson_start(6, 23, "std::out_ptr and std::inout_ptr");

    tut::exercise("6.1", "fix the compile error");
    tut::fixed("conn received connection " + tut::str(exercise_6_1()) + " from the C API");

    tut::exercise("6.2", "complete the code");
    {
        ConnectionPtr conn(new Connection{7}, &close_connection);
        renew(conn);
        if (!tut::check("conn->id after renew(conn)", conn ? conn->id : -1, 8))
            tut::hint("renew_connection(std::inout_ptr(conn), 8);");
    }

    return tut::lesson_end(6, lastLesson);
#else
    (void)lastLesson;
    return tut::unavailable(6, 23, "std::out_ptr and std::inout_ptr", "the standard library has no std::out_ptr");
#endif
}

} // namespace l06

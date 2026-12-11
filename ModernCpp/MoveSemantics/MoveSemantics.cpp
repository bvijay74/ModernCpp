// =============================================================================
// MoveSemantics.cpp  --  learn move semantics from C++11 to C++23 by fixing
//                        and completing code
// =============================================================================
// 1. Choose a lesson in CurrentLesson.h  (#define LESSON 1)
// 2. Build. A lesson may start with compile errors on purpose: read them in
//    the Error List, fix the code in lessons/Lxx_*.h, build again.
// 3. Run. Exercises you still have to complete show up in red, solved ones in
//    green. When everything is green the lesson is complete.
// The concept and the solutions of each lesson: docs/LessonNN_*.md
// =============================================================================

#include "CurrentLesson.h"
#include "Tutorial.h"

const int kLastLesson = 10;

#if (LESSON == 0 || LESSON == 1) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L01_Cpp11_RvalueReferences.h"
#endif
#if (LESSON == 0 || LESSON == 2) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L02_Cpp11_MoveOperations.h"
#endif
#if (LESSON == 0 || LESSON == 3) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L03_Cpp11_StdMove.h"
#endif
#if (LESSON == 0 || LESSON == 4) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L04_Cpp11_NoexceptAndVector.h"
#endif
#if (LESSON == 0 || LESSON == 5) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L05_Cpp11_PerfectForwarding.h"
#endif
#if (LESSON == 0 || LESSON == 6) && TUTORIAL_COMPILER_STD >= 14
#include "lessons/L06_Cpp14_InitCaptureExchange.h"
#endif
#if (LESSON == 0 || LESSON == 7) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L07_Cpp17_GuaranteedElision.h"
#endif
#if (LESSON == 0 || LESSON == 8) && TUTORIAL_COMPILER_STD >= 20
#include "lessons/L08_Cpp20_ConstrainedForwarding.h"
#endif
#if (LESSON == 0 || LESSON == 9) && TUTORIAL_COMPILER_STD >= 23
#include "lessons/L09_Cpp23_MoveOnlyFunction.h"
#endif
#if (LESSON == 0 || LESSON == 10) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L10_Capstone.h"
#endif

int main()
{
    tut::enable_colours();
    std::cout << tut::BOLD << "Move semantics tutorial" << tut::RESET << "   (compiler: C++" << TUTORIAL_COMPILER_STD
              << ", LESSON " << LESSON << " in CurrentLesson.h)\n";

    int completed = 0;

#if LESSON == 0 || LESSON == 1
#if TUTORIAL_COMPILER_STD >= 11
    completed += l01::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(1, 11, "lvalues, rvalues and rvalue references", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 2
#if TUTORIAL_COMPILER_STD >= 11
    completed += l02::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(2, 11, "the move constructor and move assignment", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 3
#if TUTORIAL_COMPILER_STD >= 11
    completed += l03::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(3, 11, "std::move and move-only types", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 4
#if TUTORIAL_COMPILER_STD >= 11
    completed += l04::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(4, 11, "noexcept moves, std::vector growth and emplace_back", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 5
#if TUTORIAL_COMPILER_STD >= 11
    completed += l05::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(5, 11, "forwarding references and std::forward", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 6
#if TUTORIAL_COMPILER_STD >= 14
    completed += l06::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(6, 14, "init-capture and std::exchange", "set the compiler to C++14 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 7
#if TUTORIAL_COMPILER_STD >= 17
    completed += l07::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(7, 17, "guaranteed copy elision and node handles", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 8
#if TUTORIAL_COMPILER_STD >= 20
    completed += l08::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(8, 20, "constraining forwarding constructors, pack init-capture", "set the compiler to C++20 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 9
#if TUTORIAL_COMPILER_STD >= 23
    completed += l09::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(9, 23, "std::move_only_function and deducing this", "set the compiler to C++23 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 10
#if TUTORIAL_COMPILER_STD >= 11
    completed += l10::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(10, 11, "capstone: moving big data instead of copying it", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0
    std::cout << '\n' << tut::BOLD << completed << " of " << kLastLesson << " lessons complete." << tut::RESET << '\n';
#elif LESSON < 0 || LESSON > 10
    std::cout << '\n'
              << tut::RED << "There is no lesson " << LESSON << ". Lessons 1 to " << kLastLesson
              << " are available - see CurrentLesson.h." << tut::RESET << '\n';
#endif
    (void)completed;
    return 0;
}

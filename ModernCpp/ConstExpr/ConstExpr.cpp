// =============================================================================
// ConstExpr.cpp  --  learn constexpr from C++11 to C++23 by fixing and
//                    completing code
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

const int kLastLesson = 13;

#if (LESSON == 0 || LESSON == 1) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L01_Cpp11_ConstVsConstexpr.h"
#endif
#if (LESSON == 0 || LESSON == 2) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L02_Cpp11_ConstexprFunctions.h"
#endif
#if (LESSON == 0 || LESSON == 3) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L03_Cpp11_LiteralTypes.h"
#endif
#if (LESSON == 0 || LESSON == 4) && TUTORIAL_COMPILER_STD >= 14
#include "lessons/L04_Cpp14_RelaxedConstexpr.h"
#endif
#if (LESSON == 0 || LESSON == 5) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L05_Cpp17_IfConstexpr.h"
#endif
#if (LESSON == 0 || LESSON == 6) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L06_Cpp17_ConstexprLambdas.h"
#endif
#if (LESSON == 0 || LESSON == 7) && TUTORIAL_COMPILER_STD >= 20
#include "lessons/L07_Cpp20_Consteval.h"
#endif
#if (LESSON == 0 || LESSON == 8) && TUTORIAL_COMPILER_STD >= 20
#include "lessons/L08_Cpp20_Constinit.h"
#endif
#if (LESSON == 0 || LESSON == 9) && TUTORIAL_COMPILER_STD >= 20
#include "lessons/L09_Cpp20_IsConstantEvaluated.h"
#endif
#if (LESSON == 0 || LESSON == 10) && TUTORIAL_COMPILER_STD >= 20
#include "lessons/L10_Cpp20_ConstexprAllocation.h"
#endif
#if (LESSON == 0 || LESSON == 11) && TUTORIAL_COMPILER_STD >= 23
#include "lessons/L11_Cpp23_IfConsteval.h"
#endif
#if (LESSON == 0 || LESSON == 12) && TUTORIAL_COMPILER_STD >= 23
#include "lessons/L12_Cpp23_RelaxedRules.h"
#endif
#if (LESSON == 0 || LESSON == 13) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L13_Capstone.h"
#endif

int main()
{
    tut::enable_colours();
    std::cout << tut::BOLD << "constexpr tutorial" << tut::RESET << "   (compiler: C++" << TUTORIAL_COMPILER_STD
              << ", LESSON " << LESSON << " in CurrentLesson.h)\n";

    int completed = 0;

#if LESSON == 0 || LESSON == 1
#if TUTORIAL_COMPILER_STD >= 11
    completed += l01::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(1, 11, "const vs constexpr", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 2
#if TUTORIAL_COMPILER_STD >= 11
    completed += l02::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(2, 11, "constexpr functions", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 3
#if TUTORIAL_COMPILER_STD >= 11
    completed += l03::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(3, 11, "constexpr constructors", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 4
#if TUTORIAL_COMPILER_STD >= 14
    completed += l04::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(4, 14, "relaxed constexpr functions", "set the compiler to C++14 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 5
#if TUTORIAL_COMPILER_STD >= 17
    completed += l05::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(5, 17, "if constexpr", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 6
#if TUTORIAL_COMPILER_STD >= 17
    completed += l06::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(6, 17, "constexpr lambdas, std::array, std::string_view", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 7
#if TUTORIAL_COMPILER_STD >= 20
    completed += l07::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(7, 20, "consteval", "set the compiler to C++20 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 8
#if TUTORIAL_COMPILER_STD >= 20
    completed += l08::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(8, 20, "constinit", "set the compiler to C++20 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 9
#if TUTORIAL_COMPILER_STD >= 20
    completed += l09::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(9, 20, "std::is_constant_evaluated()", "set the compiler to C++20 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 10
#if TUTORIAL_COMPILER_STD >= 20
    completed += l10::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(10, 20, "std::vector and std::string at compile time", "set the compiler to C++20 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 11
#if TUTORIAL_COMPILER_STD >= 23
    completed += l11::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(11, 23, "if consteval", "set the compiler to C++23 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 12
#if TUTORIAL_COMPILER_STD >= 23
    completed += l12::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(12, 23, "static constexpr locals, constexpr std::unique_ptr", "set the compiler to C++23 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 13
#if TUTORIAL_COMPILER_STD >= 17
    completed += l13::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(13, 17, "capstone: compile-time lookup tables", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0
    std::cout << '\n' << tut::BOLD << completed << " of " << kLastLesson << " lessons complete." << tut::RESET << '\n';
#elif LESSON < 0 || LESSON > 13
    std::cout << '\n'
              << tut::RED << "There is no lesson " << LESSON << ". Lessons 1 to " << kLastLesson
              << " are available - see CurrentLesson.h." << tut::RESET << '\n';
#endif
    (void)completed;
    return 0;
}

// =============================================================================
// Lambdas.cpp  --  learn lambdas from C++11 to C++23 by fixing and completing code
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

const int kLastLesson = 7;

#if (LESSON == 0 || LESSON == 1) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L01_Cpp11_LambdaBasics.h"
#endif
#if (LESSON == 0 || LESSON == 2) && TUTORIAL_COMPILER_STD >= 11
#include "lessons/L02_Cpp11_LambdaObjects.h"
#endif
#if (LESSON == 0 || LESSON == 3) && TUTORIAL_COMPILER_STD >= 14
#include "lessons/L03_Cpp14_GenericLambdas.h"
#endif
#if (LESSON == 0 || LESSON == 4) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L04_Cpp17_CaptureThisOverloaded.h"
#endif
#if (LESSON == 0 || LESSON == 5) && TUTORIAL_COMPILER_STD >= 20
#include "lessons/L05_Cpp20_TemplateLambdas.h"
#endif
#if (LESSON == 0 || LESSON == 6) && TUTORIAL_COMPILER_STD >= 23
#include "lessons/L06_Cpp23_RecursiveLambdas.h"
#endif
#if (LESSON == 0 || LESSON == 7) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L07_Capstone.h"
#endif

int main()
{
    tut::enable_colours();
    std::cout << tut::BOLD << "Lambdas tutorial" << tut::RESET << "   (compiler: C++" << TUTORIAL_COMPILER_STD
              << ", LESSON " << LESSON << " in CurrentLesson.h)\n";

    int completed = 0;

#if LESSON == 0 || LESSON == 1
#if TUTORIAL_COMPILER_STD >= 11
    completed += l01::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(1, 11, "lambda expressions and captures", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 2
#if TUTORIAL_COMPILER_STD >= 11
    completed += l02::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(2, 11, "lambdas are objects: types, std::function, mutable", "set the compiler to C++11 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 3
#if TUTORIAL_COMPILER_STD >= 14
    completed += l03::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(3, 14, "generic lambdas and init-capture", "set the compiler to C++14 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 4
#if TUTORIAL_COMPILER_STD >= 17
    completed += l04::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(4, 17, "capturing *this, and the overloaded pattern", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 5
#if TUTORIAL_COMPILER_STD >= 20
    completed += l05::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(5, 20, "template lambdas and stateless lambdas as types", "set the compiler to C++20 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 6
#if TUTORIAL_COMPILER_STD >= 23
    completed += l06::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(6, 23, "recursive lambdas with deducing this", "set the compiler to C++23 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 7
#if TUTORIAL_COMPILER_STD >= 17
    completed += l07::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(7, 17, "capstone: passing behaviour around", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0
    std::cout << '\n' << tut::BOLD << completed << " of " << kLastLesson << " lessons complete." << tut::RESET << '\n';
#elif LESSON < 0 || LESSON > 7
    std::cout << '\n'
              << tut::RED << "There is no lesson " << LESSON << ". Lessons 1 to " << kLastLesson
              << " are available - see CurrentLesson.h." << tut::RESET << '\n';
#endif
    (void)completed;
    return 0;
}

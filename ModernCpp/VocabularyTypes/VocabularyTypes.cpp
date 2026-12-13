// =============================================================================
// VocabularyTypes.cpp  --  learn vocabulary types from C++17 to C++23 by fixing and completing code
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

const int kLastLesson = 6;

#if (LESSON == 0 || LESSON == 1) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L01_Cpp17_Optional.h"
#endif
#if (LESSON == 0 || LESSON == 2) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L02_Cpp17_Variant.h"
#endif
#if (LESSON == 0 || LESSON == 3) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L03_Cpp17_StringViewAny.h"
#endif
#if (LESSON == 0 || LESSON == 4) && TUTORIAL_COMPILER_STD >= 20
#include "lessons/L04_Cpp20_Span.h"
#endif
#if (LESSON == 0 || LESSON == 5) && TUTORIAL_COMPILER_STD >= 23
#include "lessons/L05_Cpp23_Expected.h"
#endif
#if (LESSON == 0 || LESSON == 6) && TUTORIAL_COMPILER_STD >= 17
#include "lessons/L06_Capstone.h"
#endif

int main()
{
    tut::enable_colours();
    std::cout << tut::BOLD << "Vocabulary types tutorial" << tut::RESET << "   (compiler: C++" << TUTORIAL_COMPILER_STD
              << ", LESSON " << LESSON << " in CurrentLesson.h)\n";

    int completed = 0;

#if LESSON == 0 || LESSON == 1
#if TUTORIAL_COMPILER_STD >= 17
    completed += l01::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(1, 17, "std::optional: a value, or nothing", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 2
#if TUTORIAL_COMPILER_STD >= 17
    completed += l02::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(2, 17, "std::variant: one of several types", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 3
#if TUTORIAL_COMPILER_STD >= 17
    completed += l03::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(3, 17, "std::string_view and std::any", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 4
#if TUTORIAL_COMPILER_STD >= 20
    completed += l04::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(4, 20, "std::span: a view of contiguous elements", "set the compiler to C++20 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 5
#if TUTORIAL_COMPILER_STD >= 23
    completed += l05::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(5, 23, "std::expected: a value, or the reason why not", "set the compiler to C++23 or later");
#endif
#endif

#if LESSON == 0 || LESSON == 6
#if TUTORIAL_COMPILER_STD >= 17
    completed += l06::run(kLastLesson) ? 1 : 0;
#else
    tut::unavailable(6, 17, "capstone: say what the data really is", "set the compiler to C++17 or later");
#endif
#endif

#if LESSON == 0
    std::cout << '\n' << tut::BOLD << completed << " of " << kLastLesson << " lessons complete." << tut::RESET << '\n';
#elif LESSON < 0 || LESSON > 6
    std::cout << '\n'
              << tut::RED << "There is no lesson " << LESSON << ". Lessons 1 to " << kLastLesson
              << " are available - see CurrentLesson.h." << tut::RESET << '\n';
#endif
    (void)completed;
    return 0;
}

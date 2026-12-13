// =============================================================================
// LESSON 5 [C++23]  std::expected: a value, or the reason why not
// =============================================================================
// std::optional says "no value" but not WHY. std::expected<T, E> (in
// <expected>) holds either the expected value T or an error E:
//
//   std::expected<int, std::string> parse_rating(std::string_view text);
//   return 1500;                                // success
//   return std::unexpected("not a number");     // failure, with a reason
//
//   auto r = parse_rating("1500");
//   if (r)              ...   // true if it holds a value
//   *r, r.value()             // the value (value() throws if it is an error)
//   r.error()                 // the error (only if !r)
//   r.value_or(0)             // the value, or 0
//
// Monadic operations (C++23) chain steps without if-statements:
//   r.transform(f)     if r has a value, apply f to it; else keep the error
//   r.and_then(g)      like transform, but g itself returns an expected
//   r.or_else(h)       handle the error
//
// Like optional, an expected<T, E> doesn't convert to T implicitly.
//
// YOUR TASKS
//   5.3       fix the compile error
//   5.1, 5.2  complete the code
//
// Explanations and solutions: docs/Lesson05_Expected.md
// =============================================================================
#pragma once

#include <string>
#include <string_view>

#include "../Tutorial.h"

#if __has_include(<expected>)
#include <expected>
#endif

#if defined(__cpp_lib_expected) && __cpp_lib_expected >= 202211L
#define L05_AVAILABLE 1
#else
#define L05_AVAILABLE 0
#endif

namespace l05 {

#if L05_AVAILABLE

// -----------------------------------------------------------------------------
// EXERCISE 5.1  [complete the code]
// -----------------------------------------------------------------------------
// parse_rating() turns text such as "1500" into a number. Text with anything
// but digits must give the error "not a number" - right now it gives 0.
inline std::expected<int, std::string> parse_rating(std::string_view text)
{
    int value = 0;
    for (char c : text) {
        if (c < '0' || c > '9')
            return 0;   // TODO: the error "not a number"
        value = value * 10 + (c - '0');
    }
    return value;
}

// -----------------------------------------------------------------------------
// EXERCISE 5.2  [complete the code]
// -----------------------------------------------------------------------------
// boosted() parses the rating and adds a bonus of 100 - but only if parsing
// succeeded; an error must be passed on unchanged. Use transform().
inline std::expected<int, std::string> boosted(std::string_view text)
{
    return parse_rating(text);   // TODO
}

// -----------------------------------------------------------------------------
// EXERCISE 5.3  [fix the compile error]
// -----------------------------------------------------------------------------
// The text is a valid number, so rating should simply be the parsed value.
// An expected doesn't turn into an int by itself. Fix the initialisation.
inline int exercise_5_3()
{
    int rating = parse_rating("2100");
    return rating;
}

#endif

// -----------------------------------------------------------------------------
// run()
// -----------------------------------------------------------------------------
inline bool run(int lastLesson)
{
#if L05_AVAILABLE
    tut::lesson_start(5, 23, "std::expected: a value, or the reason why not");

    tut::exercise("5.1", "complete the code");
    auto bad = parse_rating("15x0");
    bool ok = tut::check("parse_rating(\"1500\")", parse_rating("1500").value_or(-1), 1500);
    ok = tut::check("parse_rating(\"15x0\") holds a value?", bad ? "yes" : "no", "no") && ok;
    ok = tut::check("parse_rating(\"15x0\").error()", bad ? std::string("(none)") : bad.error(), "not a number") && ok;
    if (!ok)
        tut::hint("return std::unexpected(\"not a number\");");

    tut::exercise("5.2", "complete the code");
    auto good = boosted("1500");
    auto failed = boosted("abc");
    ok = tut::check("boosted(\"1500\")", good.value_or(-1), 1600);
    ok = tut::check("boosted(\"abc\").error()", failed ? std::string("(none)") : failed.error(), "not a number") && ok;
    if (!ok)
        tut::hint("return parse_rating(text).transform([](int r) { return r + 100; });");

    tut::exercise("5.3", "fix the compile error");
    tut::fixed("the parsed rating: " + tut::str(exercise_5_3()));

    return tut::lesson_end(5, lastLesson);
#else
    (void)lastLesson;
    return tut::unavailable(5, 23, "std::expected: a value, or the reason why not",
                            "the standard library has no std::expected with transform()");
#endif
}

} // namespace l05

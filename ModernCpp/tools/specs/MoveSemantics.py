"""Test spec for the MoveSemantics tutorial - see tools/check_lessons.py.

For every lesson: the minimum standard, the lesson file, and three things:
  fixes      (old, new) pairs that fix the "fix the compile error" exercises
  solutions  (old, new) pairs that complete the "complete the code" exercises
  todo       how many exercises stay red when only the fixes are applied
  conditional_fixes  (optional) the fix exercises sit behind a feature-test
                     macro, so the start state may legitimately build
Each "old" text must occur exactly once in the lesson file.
"""


MAIN = "MoveSemantics.cpp"

SPEC = {
 1: dict(std=11, file="L01_Cpp11_RvalueReferences.h", todo=1,
   fixes=[("    int& r = 10;","    int&& r = 10;"), ("    int&& rx = x;","    int& rx = x;")],
   solutions=[('// TODO: add an overload  std::string kind(std::string&&)  that returns "rvalue"\n','std::string kind(std::string&&) { return "rvalue"; }\n')]),
 2: dict(std=11, file="L02_Cpp11_MoveOperations.h", todo=3, fixes=[],
   solutions=[("""    Buffer(Buffer&& other) : data_(new int[other.size_]), size_(other.size_)
    {
        // TODO: steal instead of copying (and remove these two lines)
        ++Heap::allocations();
        std::copy(other.data_, other.data_ + size_, data_);
    }""","""    Buffer(Buffer&& other) noexcept : data_(other.data_), size_(other.size_)
    {
        other.data_ = nullptr;
        other.size_ = 0;
    }"""),
    ("""        // TODO: replace this copy with a move
        return *this = static_cast<const Buffer&>(other);""","""        if (this != &other) {
            if (data_) {
                delete[] data_;
                ++Heap::frees();
            }
            data_ = other.data_;
            size_ = other.size_;
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;"""),
    ("    ~Player() {}   // TODO\n","")]),
 3: dict(std=11, file="L03_Cpp11_StdMove.h", todo=2,
   fixes=[("    int value = keep(box);","    int value = keep(std::move(box));"),
          ("    std::unique_ptr<int> release() { return item_; }","    std::unique_ptr<int> release() { return std::move(item_); }")],
   solutions=[("sample_(s) {}   // TODO: move s into sample_","sample_(std::move(s)) {}"),
              ('    const tut::Tracked a("melody");   // TODO','    tut::Tracked a("melody");')]),
 4: dict(std=11, file="L04_Cpp11_NoexceptAndVector.h", todo=2, fixes=[],
   solutions=[("    Note(Note&& other) : sound_(std::move(other.sound_)) {}   // TODO","    Note(Note&& other) noexcept : sound_(std::move(other.sound_)) {}"),
              ('''    v.push_back(tut::Tracked("do"));   // TODO
    v.push_back(tut::Tracked("re"));   // TODO
    v.push_back(tut::Tracked("mi"));   // TODO''','''    v.emplace_back("do");
    v.emplace_back("re");
    v.emplace_back("mi");''')]),
 5: dict(std=11, file="L05_Cpp11_PerfectForwarding.h", todo=1,
   fixes=[("std::forward(item));","std::forward<T>(item));")],
   solutions=[("    store.push_back(item);   // TODO","    store.push_back(std::forward<T>(item));")]),
 6: dict(std=14, file="L06_Cpp14_InitCaptureExchange.h", todo=1,
   fixes=[("    auto announce = [score] { return *score; };","    auto announce = [score = std::move(score)] { return *score; };")],
   solutions=[("id_(other.id_) {}   // TODO: use std::exchange","id_(std::exchange(other.id_, -1)) {}")]),
 7: dict(std=17, file="L07_Cpp17_GuaranteedElision.h", todo=1,
   fixes=[("    Court court(number);\n    return court;","    return Court(number);")],
   solutions=[("""    to.insert(std::make_pair(1, from.at(1)));   // TODO
    from.erase(1);                              // TODO""","""    to.insert(from.extract(1));""")]),
 8: dict(std=20, file="L08_Cpp20_ConstrainedForwarding.h", todo=1,
   fixes=[("    template <typename T>   // <- the requires-clause goes on the next line\n","    template <typename T>\n        requires std::constructible_from<tut::Tracked, T>\n")],
   solutions=[("    return [args...] { return join(args...); };   // TODO","    return [... args = std::forward<Args>(args)] { return join(args...); };")]),
 9: dict(std=23, file="L09_Cpp23_MoveOnlyFunction.h", todo=1,
   # 9.1 is behind __cpp_lib_move_only_function - libc++ still lacks it
   conditional_fixes=True,
   fixes=[("    std::function<int()> on_point","    std::move_only_function<int()> on_point")],
   solutions=[("        return self.item;   // TODO","        return std::forward<Self>(self).item;")]),
 10: dict(std=11, file="L10_Capstone.h", todo=3, fixes=[],
   solutions=[("    return clip(amplify(recording, 4.0f), 1.0f);   // TODO","    return clip(amplify(std::move(recording), 4.0f), 1.0f);"),
              ("""    // TODO: move from[index] to the end of `to`, then erase it from `from`
    (void)from;
    (void)to;
    (void)index;""","""    to.push_back(std::move(from[index]));
    from.erase(from.begin() + static_cast<std::ptrdiff_t>(index));"""),
              ("""    Matrix tmp = a;   // TODO
    a = b;            // TODO
    b = tmp;          // TODO""","""    Matrix tmp = std::move(a);
    a = std::move(b);
    b = std::move(tmp);""")]),
}

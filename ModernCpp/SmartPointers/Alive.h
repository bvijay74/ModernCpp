// =============================================================================
// Alive.h  --  a type that counts how many of its objects exist right now
// =============================================================================
// Smart pointers are about WHEN objects are destroyed. tut::Alive makes that
// visible:
//
//   int before = tut::Alive::count();
//   { auto p = std::make_shared<tut::Alive>("song"); }   // created and destroyed
//   tut::Alive::count() - before   -> 0: nothing leaked
//
// This file must compile as C++11, so it only uses C++11 features.
// =============================================================================
#pragma once

#include <string>
#include <utility>

namespace tut {

class Alive {
public:
    explicit Alive(std::string name = "unnamed") : name_(std::move(name)) { ++count(); }
    Alive(const Alive& other) : name_(other.name_) { ++count(); }
    Alive& operator=(const Alive& other) = default;
    ~Alive() { --count(); }

    const std::string& name() const { return name_; }

    // number of Alive objects that exist at this moment
    static int& count()
    {
        static int n = 0;
        return n;
    }

private:
    std::string name_;
};

} // namespace tut

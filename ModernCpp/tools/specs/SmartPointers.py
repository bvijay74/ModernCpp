"""Test spec for the SmartPointers tutorial - see tools/check_lessons.py.

For every lesson: the minimum standard, the lesson file, and three things:
  fixes      (old, new) pairs that fix the "fix the compile error" exercises
  solutions  (old, new) pairs that complete the "complete the code" exercises
  todo       how many exercises stay red when only the fixes are applied
  conditional_fixes  (optional) the fix exercises sit behind a feature-test
                     macro, so the start state may legitimately build
Each "old" text must occur exactly once in the lesson file.
"""

MAIN = "SmartPointers.cpp"

SPEC = {
 1: dict(std=11, file="L01_Cpp11_UniquePtr.h", todo=2,
   fixes=[("    std::unique_ptr<int> score = new int(42);", "    std::unique_ptr<int> score(new int(42));")],
   solutions=[("    // TODO: destroy the object p owns\n    (void)p;\n", "    p.reset();\n"),
              ("    // TODO: allocate n ints and store i * i in element i\n    (void)n;\n    return nullptr;\n",
               "    std::unique_ptr<int[]> a(new int[n]);\n    for (int i = 0; i < n; ++i)\n        a[i] = i * i;\n    return a;\n")]),
 2: dict(std=11, file="L02_Cpp11_CustomDeleters.h", todo=2,
   fixes=[("c(open_connection(1));", "c(open_connection(1), &close_connection);")],
   solutions=[("        // TODO: close the connection\n        (void)c;\n", "        close_connection(c);\n"),
              ("    std::shared_ptr<Connection> shared(open_connection(3));   // TODO",
               "    std::shared_ptr<Connection> shared(open_connection(3), close_connection);")]),
 3: dict(std=11, file="L03_Cpp11_SharedPtr.h", todo=2,
   fixes=[("    std::shared_ptr<Song> ours = mine;", "    std::shared_ptr<Song> ours = std::move(mine);")],
   solutions=[("    // TODO: add song to both playlists\n    (void)song;\n    (void)road_trip;\n    (void)workout;\n",
               "    road_trip.push_back(song);\n    workout.push_back(song);\n"),
              ("inline int owners_seen_by(std::shared_ptr<Song> song)   // TODO",
               "inline int owners_seen_by(const std::shared_ptr<Song>& song)")]),
 4: dict(std=11, file="L04_Cpp11_WeakPtr.h", todo=3, fixes=[],
   solutions=[("    std::shared_ptr<Node> parent;   // TODO: a child must not own its parent", "    std::weak_ptr<Node> parent;"),
              ('    (void)watched;\n    return "?";   // TODO\n',
               '    if (std::shared_ptr<tut::Alive> p = watched.lock())\n        return p->name();\n    return "gone";\n'),
              ("struct Player /* TODO */ {", "struct Player : std::enable_shared_from_this<Player> {"),
              ("        // TODO: add a shared_ptr to this player to team.members\n        (void)team;\n",
               "        team.members.push_back(shared_from_this());\n")]),
 5: dict(std=17, file="L05_Cpp17_SharedArrays.h", todo=1,
   fixes=[("    std::shared_ptr<int> scores(new int[3]{15, 30, 40});", "    std::shared_ptr<int[]> scores(new int[3]{15, 30, 40});")],
   solutions=[("    (void)n;\n    return nullptr;   // TODO\n", "    return std::make_shared<double[]>(n, 0.5);\n")]),
 6: dict(std=23, file="L06_Cpp23_OutPtr.h", todo=1, conditional_fixes=True,
   fixes=[("    create_connection(7, &conn);", "    create_connection(7, std::out_ptr(conn));")],
   solutions=[("    // TODO: call renew_connection(..., 8)\n    (void)conn;\n", "    renew_connection(std::inout_ptr(conn), 8);\n")]),
 7: dict(std=14, file="L07_Capstone.h", todo=3, fixes=[],
   solutions=[('        return "?";   // TODO\n',
               '        if (std::shared_ptr<Enemy> target = target_.lock()) {\n            target->health -= 50;\n            return "hit " + target->name;\n        }\n        return "target lost";\n'),
              ("    (void)enemy;\n    return nullptr;   // TODO\n", "    return std::move(enemy.loot);\n"),
              ("        // TODO: return the cached sample if it still exists\n",
               "        if (std::shared_ptr<Sample> sample = cache_[name].lock())\n            return sample;\n")]),
}

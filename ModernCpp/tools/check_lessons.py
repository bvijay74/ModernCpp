#!/usr/bin/env python3
"""check_lessons.py - test every lesson of a tutorial project in three states.

For each lesson, compiler and C++ standard:
  start   the lesson as the learner gets it. Lessons with "fix the compile
          error" exercises must FAIL to build; the others must build.
  fixed   only the compile errors fixed: must build without warnings and
          report exactly `todo` unfinished exercises (the red TODO lines).
          Warnings listed in the spec's `fixed_warnings` are allowed here,
          for exercises whose unsolved code is meant to make the compiler
          warn.
  solved  everything completed: must build without warnings and print
          "Lesson N complete!".
Finally LESSON 0 (all lessons) is built in the solved state.

The fixes and solutions come from tools/specs/<Project>.py. The project folder
itself is never changed: all work happens in a temporary copy.

Usage (from the solution folder):
    python3 tools/check_lessons.py ConstExpr
    python3 tools/check_lessons.py MoveSemantics --compilers clang++ --std 17 20
    python3 tools/check_lessons.py ConstExpr --lessons 7 8 --show-errors

Needs Python 3.8+ and clang++ and/or g++ on the PATH (Linux, macOS, WSL).
Exit code 0 when every check passes, 1 otherwise.
"""

import argparse
import concurrent.futures
import importlib.util
import os
import re
import shutil
import subprocess
import sys
import tempfile

STANDARDS = {"11": 11, "14": 14, "17": 17, "20": 20, "23": 23}
STD_FLAG = {"11": "c++11", "14": "c++14", "17": "c++17", "20": "c++20", "23": "c++2b"}
ANSI = re.compile(r"\x1b\[[0-9;]*m")


def load_spec(root, project):
    path = os.path.join(root, "tools", "specs", project + ".py")
    spec = importlib.util.spec_from_file_location("spec_" + project, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module.MAIN, module.SPEC


def make_state(src, dst, spec, state):
    """Copy the project to dst and apply the fixes/solutions for `state`."""
    shutil.copytree(src, dst, ignore=shutil.ignore_patterns(
        "_archive*", "build", "x64", ".vs", ".vscode", "*.exe", "*.pdb", "docs"))
    problems = []
    for n, lesson in spec.items():
        path = os.path.join(dst, "lessons", lesson["file"])
        with open(path, encoding="utf-8") as f:
            text = f.read()
        pairs = []
        if state in ("fixed", "solved"):
            pairs += lesson["fixes"]
        if state == "solved":
            pairs += lesson["solutions"]
        for old, new in pairs:
            count = text.count(old)
            if count != 1:
                problems.append("L%d %s: spec text found %d times (must be 1): %r" % (n, state, count, old[:60]))
                continue
            text = text.replace(old, new)
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
    return problems


def build_and_run(state_dir, main, lesson, compiler, std):
    """Build one lesson in a private copy and run it.

    Returns (built, errors, stderr, stdout, run_error). run_error is None when
    the program exited with status 0, else a description of the crash or hang.
    """
    work = tempfile.mkdtemp(prefix="lesson_")
    try:
        job = os.path.join(work, "p")
        shutil.copytree(state_dir, job)
        current = os.path.join(job, "CurrentLesson.h")
        with open(current, encoding="utf-8") as f:
            text = f.read()
        with open(current, "w", encoding="utf-8") as f:
            f.write(re.sub(r"#define LESSON -?\d+", "#define LESSON %d" % lesson, text))
        exe = os.path.join(work, "lesson")
        command = compiler.split()   # e.g. "clang++ -stdlib=libc++"
        result = subprocess.run(command + ["-std=" + STD_FLAG[std], "-Wall", os.path.join(job, main), "-o", exe],
                                capture_output=True, text=True)
        errors = len(re.findall(r"\berror\b:", result.stderr))
        if result.returncode != 0:
            return False, errors, result.stderr, "", None
        try:
            run = subprocess.run([exe], capture_output=True, text=True, timeout=60)
        except subprocess.TimeoutExpired as e:
            out = e.stdout.decode(errors="replace") if isinstance(e.stdout, bytes) else (e.stdout or "")
            return True, errors, result.stderr, ANSI.sub("", out), "timed out after 60 s"
        run_error = None
        if run.returncode != 0:   # main() always returns 0: anything else is a crash
            run_error = "exited with status %d\n%s" % (run.returncode, run.stderr[-1500:])
        return True, errors, result.stderr, ANSI.sub("", run.stdout), run_error
    finally:
        shutil.rmtree(work, ignore_errors=True)


def check_job(states, main, n, lesson, compiler, std):
    """All three states of one lesson with one compiler and standard."""
    tag = "L%-2d %-8s C++%s" % (n, compiler, std)   # compiler may include flags
    problems, cells = [], []

    built, errors, err, out, run_error = build_and_run(states["start"], main, n, compiler, std)
    if run_error:
        problems.append("%s start: program %s" % (tag, run_error))
    if built and "Not available" in out and "Exercise" not in out:
        return tag + "  not available with this compiler", problems, ""
    # A lesson may guard its fix exercises with a feature-test macro. Where the
    # compiler or library lacks the feature the broken code is preprocessed
    # away, so the start state builds and the lesson says "Not available".
    fixes_compiled_out = lesson.get("conditional_fixes") and "Not available" in out
    if lesson["fixes"] and built and not fixes_compiled_out:
        problems.append("%s start: builds, but the lesson has compile-error exercises" % tag)
    if not lesson["fixes"] and not built:
        problems.append("%s start: should build:\n%s" % (tag, err[:1500]))
    cells.append("start %d err" % errors)
    start_errors = err

    for state in ("fixed", "solved"):
        built, _, err, out, run_error = build_and_run(states[state], main, n, compiler, std)
        if not built:
            problems.append("%s %s: build failed:\n%s" % (tag, state, err[:1500]))
            cells.append(state + " BUILD FAILED")
            continue
        if run_error:
            problems.append("%s %s: program %s\n%s" % (tag, state, run_error, out[-1500:]))
            cells.append(state + " CRASHED")
            continue
        warnings = [line for line in err.splitlines() if "warning:" in line]
        if state == "fixed":   # warnings the unsolved exercises are meant to cause
            allowed = lesson.get("fixed_warnings", [])
            warnings = [w for w in warnings if not any(a in w for a in allowed)]
        if warnings:
            problems.append("%s %s: warnings:\n  %s" % (tag, state, "\n  ".join(warnings[:5])))
        if "Not available" in out and "Exercise" not in out:
            cells.append(state + " not available")
            continue
        m = re.search(r"Lesson \d+: (\d+) exercises? still to do", out)
        todo = int(m.group(1)) if m else 0
        want = lesson["todo"] if state == "fixed" else 0
        # an exercise the compiler can't do or can't check is skipped
        partly = "Not available" in out or "Check it yourself" in out
        if (todo != want and not (partly and todo < want)) or (todo == 0 and "complete!" not in out):
            problems.append("%s %s: %d exercise(s) still to do, expected %d\n%s" % (tag, state, todo, want, out[-1500:]))
        cells.append("%s todo=%d" % (state, todo))
    return tag + "  " + " | ".join(cells), problems, start_errors


def main():
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("project", help="ConstExpr or MoveSemantics (a folder with tools/specs/<name>.py)")
    parser.add_argument("--compilers", nargs="+", default=["clang++", "g++"],
                        help='default: clang++ g++. A compiler may carry flags: "clang++ -stdlib=libc++"')
    parser.add_argument("--std", nargs="+", default=list(STANDARDS), choices=list(STANDARDS), help="default: all")
    parser.add_argument("--lessons", nargs="+", type=int, help="default: all")
    parser.add_argument("--show-errors", action="store_true", help="print the compile errors of the start state")
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 2)
    args = parser.parse_args()

    main_file, spec = load_spec(root, args.project)
    if args.lessons:
        spec = {n: l for n, l in spec.items() if n in args.lessons}
    compilers = [c for c in args.compilers if shutil.which(c.split()[0])]
    for c in args.compilers:
        if c not in compilers:
            print("skipping %s: not found on the PATH" % c)
    if not compilers:
        print("no compiler found")
        return 1

    tmp = tempfile.mkdtemp(prefix="check_lessons_")
    try:
        states, problems = {}, []
        for state in ("start", "fixed", "solved"):
            states[state] = os.path.join(tmp, state)
            problems += make_state(os.path.join(root, args.project), states[state], spec, state)

        jobs = [(n, l, c, s) for n, l in sorted(spec.items()) for c in compilers for s in args.std
                if STANDARDS[s] >= l["std"]]
        with concurrent.futures.ThreadPoolExecutor(max_workers=args.jobs) as pool:
            futures = [pool.submit(check_job, states, main_file, n, l, c, s) for n, l, c, s in jobs]
            for future in futures:
                row, job_problems, start_errors = future.result()
                print(row)
                if args.show_errors and start_errors:
                    print("".join("      " + line + "\n" for line in start_errors.splitlines() if "error:" in line))
                problems += job_problems

        if not args.lessons:
            top = max(s for s in args.std)
            for c in compilers:
                tag = "LESSON 0 %s C++%s" % (c, top)
                built, _, err, out, run_error = build_and_run(states["solved"], main_file, 0, c, top)
                m = re.search(r"(\d+) of (\d+) lessons complete", out)
                print("LESSON 0, solved, %s C++%s: %s" % (c, top, m.group(0) if m else "FAILED"))
                if not built:
                    problems.append("%s: build failed:\n%s" % (tag, err[-1500:]))
                    continue
                warnings = [line for line in err.splitlines() if "warning:" in line]
                if warnings:
                    problems.append("%s: warnings:\n  %s" % (tag, "\n  ".join(warnings[:5])))
                if run_error:
                    problems.append("%s: program %s\n%s" % (tag, run_error, out[-1500:]))
                elif not m:
                    problems.append("%s: no summary line:\n%s" % (tag, out[-1500:]))
                else:
                    # whole lessons this compiler can't do are not counted as complete
                    skipped = out.count("Not available with this compiler:")
                    complete, total = int(m.group(1)), int(m.group(2))
                    if complete + skipped != total:
                        problems.append("%s: %d of %d lessons complete (%d not available)\n%s"
                                        % (tag, complete, total, skipped, out[-1500:]))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

    if problems:
        print("\n%d PROBLEM(S):" % len(problems))
        for p in problems:
            print("- " + p)
        return 1
    print("\nAll checks passed.")
    return 0


if __name__ == "__main__":
    sys.exit(main())

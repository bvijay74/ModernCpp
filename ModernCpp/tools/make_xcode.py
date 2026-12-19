#!/usr/bin/env python3
"""
make_xcode.py - (re)generate the Xcode projects and the Xcode workspace.

For every tutorial project (a folder with tools/specs/<Project>.py) it writes
    <Project>/<Project>.xcodeproj/project.pbxproj
    <Project>/<Project>.xcodeproj/xcshareddata/xcschemes/<Project>.xcscheme
and then the workspace that groups them, like ModernCpp.slnx for Visual Studio:
    ModernCpp.xcworkspace/contents.xcworkspacedata

The files listed come from the folders themselves: <Project>.cpp, the headers
next to it, lessons/*.h, docs/*.md, README.md and the CMake files. So after
adding a lesson, just run the script again:

    python3 tools/make_xcode.py            (from the ModernCpp folder)

The output is deterministic: the object IDs are derived from the file paths,
so running it twice gives the same files and a clean git diff.

Build settings, matching the Visual Studio projects:
    Debug    C++23 (-std=c++23), no optimisation
    Release  C++20 (-std=c++20)
    both     -Wall, libc++, macOS 13 or later
"""
import hashlib
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))  # the ModernCpp folder

# Same order as ModernCpp.slnx.
PROJECT_ORDER = ["ConstExpr", "MoveSemantics", "SmartPointers", "Lambdas",
                 "Containers", "TypeDeduction", "VocabularyTypes", "ClassDesign",
                 "Concepts"]

DEPLOYMENT_TARGET = "13.0"
LAST_UPGRADE = "2620"   # Xcode 26.2: stops the "update to recommended settings" prompt


def projects():
    specs = os.path.join(ROOT, "tools", "specs")
    found = sorted(f[:-3] for f in os.listdir(specs) if f.endswith(".py") and not f.startswith("_"))
    ordered = [p for p in PROJECT_ORDER if p in found]
    return ordered + [p for p in found if p not in ordered]


def oid(*parts):
    """A stable 24-hex-digit Xcode object ID."""
    return hashlib.md5("/".join(parts).encode("utf-8")).hexdigest()[:24].upper()


def q(s):
    """Quote a value for the old-style plist format when needed."""
    if s and all(c.isalnum() or c in "._/$" for c in s) and not s.startswith("$("):
        return s
    return '"' + s.replace("\\", "\\\\").replace('"', '\\"') + '"'


def file_type(name):
    ext = os.path.splitext(name)[1]
    return {".cpp": "sourcecode.cpp.cpp", ".h": "sourcecode.c.h",
            ".md": "net.daringfireball.markdown", ".json": "text.json",
            ".txt": "text"}.get(ext, "text")


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    old = None
    if os.path.exists(path):
        with open(path, encoding="utf-8") as f:
            old = f.read()
    if old != text:
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
        print("wrote", os.path.relpath(path, ROOT))


def listdir(folder, ext):
    if not os.path.isdir(folder):
        return []
    return sorted(f for f in os.listdir(folder) if f.endswith(ext))


def make_project(name):
    pdir = os.path.join(ROOT, name)
    main_cpp = name + ".cpp"
    if not os.path.exists(os.path.join(pdir, main_cpp)):
        sys.exit("%s: %s not found" % (name, main_cpp))

    # CurrentLesson.h first: it is the file the learner edits.
    top_headers = sorted(listdir(pdir, ".h"), key=lambda f: (f != "CurrentLesson.h", f))
    lessons = listdir(os.path.join(pdir, "lessons"), ".h")
    docs = listdir(os.path.join(pdir, "docs"), ".md")
    extras = [f for f in ("README.md", "CMakeLists.txt", "CMakePresets.json")
              if os.path.exists(os.path.join(pdir, f))]

    ids = {
        "project": oid(name, "project"),
        "main_group": oid(name, "group", "main"),
        "products_group": oid(name, "group", "Products"),
        "lessons_group": oid(name, "group", "lessons"),
        "docs_group": oid(name, "group", "docs"),
        "target": oid(name, "target"),
        "product": oid(name, "product"),
        "sources_phase": oid(name, "phase", "sources"),
        "main_build_file": oid(name, "buildfile", main_cpp),
        "proj_configs": oid(name, "configlist", "project"),
        "target_configs": oid(name, "configlist", "target"),
        "proj_debug": oid(name, "config", "project", "Debug"),
        "proj_release": oid(name, "config", "project", "Release"),
        "target_debug": oid(name, "config", "target", "Debug"),
        "target_release": oid(name, "config", "target", "Release"),
    }

    def fref(rel):
        return oid(name, "fileref", rel)

    file_refs = []   # (id, display name, path relative to its group)
    for f in [main_cpp] + top_headers + extras:
        file_refs.append((fref(f), f, f))
    for f in lessons:
        file_refs.append((fref("lessons/" + f), f, f))
    for f in docs:
        file_refs.append((fref("docs/" + f), f, f))

    L = []
    w = L.append
    w("// !$*UTF8*$!")
    w("{")
    w("\tarchiveVersion = 1;")
    w("\tclasses = {")
    w("\t};")
    w("\tobjectVersion = 56;")
    w("\tobjects = {")
    w("")
    w("/* Begin PBXBuildFile section */")
    w("\t\t%s /* %s in Sources */ = {isa = PBXBuildFile; fileRef = %s /* %s */; };"
      % (ids["main_build_file"], main_cpp, fref(main_cpp), main_cpp))
    w("/* End PBXBuildFile section */")
    w("")
    w("/* Begin PBXFileReference section */")
    for rid, disp, path in sorted(file_refs):
        w("\t\t%s /* %s */ = {isa = PBXFileReference; lastKnownFileType = %s; path = %s; sourceTree = \"<group>\"; };"
          % (rid, disp, file_type(disp), q(path)))
    w("\t\t%s /* %s */ = {isa = PBXFileReference; explicitFileType = \"compiled.mach-o.executable\"; includeInIndex = 0; path = %s; sourceTree = BUILT_PRODUCTS_DIR; };"
      % (ids["product"], name, q(name)))
    w("/* End PBXFileReference section */")
    w("")
    w("/* Begin PBXFrameworksBuildPhase section */")
    w("/* End PBXFrameworksBuildPhase section */")
    w("")
    w("/* Begin PBXGroup section */")

    def group(gid, children, comment, extra):
        w("\t\t%s%s = {" % (gid, " /* %s */" % comment if comment else ""))
        w("\t\t\tisa = PBXGroup;")
        w("\t\t\tchildren = (")
        for cid, cname in children:
            w("\t\t\t\t%s /* %s */," % (cid, cname))
        w("\t\t\t);")
        for line in extra:
            w("\t\t\t" + line)
        w("\t\t};")

    main_children = [(fref(f), f) for f in [main_cpp] + top_headers]
    if lessons:
        main_children.append((ids["lessons_group"], "lessons"))
    if docs:
        main_children.append((ids["docs_group"], "docs"))
    main_children += [(fref(f), f) for f in extras]
    main_children.append((ids["products_group"], "Products"))
    group(ids["main_group"], main_children, None, ["sourceTree = \"<group>\";"])
    if docs:
        group(ids["docs_group"], [(fref("docs/" + f), f) for f in docs], "docs",
              ["path = docs;", "sourceTree = \"<group>\";"])
    if lessons:
        group(ids["lessons_group"], [(fref("lessons/" + f), f) for f in lessons], "lessons",
              ["path = lessons;", "sourceTree = \"<group>\";"])
    group(ids["products_group"], [(ids["product"], name)], "Products",
          ["name = Products;", "sourceTree = \"<group>\";"])
    w("/* End PBXGroup section */")
    w("")
    w("/* Begin PBXNativeTarget section */")
    w("\t\t%s /* %s */ = {" % (ids["target"], name))
    w("\t\t\tisa = PBXNativeTarget;")
    w("\t\t\tbuildConfigurationList = %s /* Build configuration list for PBXNativeTarget \"%s\" */;"
      % (ids["target_configs"], name))
    w("\t\t\tbuildPhases = (")
    w("\t\t\t\t%s /* Sources */," % ids["sources_phase"])
    w("\t\t\t);")
    w("\t\t\tbuildRules = (")
    w("\t\t\t);")
    w("\t\t\tdependencies = (")
    w("\t\t\t);")
    w("\t\t\tname = %s;" % q(name))
    w("\t\t\tproductName = %s;" % q(name))
    w("\t\t\tproductReference = %s /* %s */;" % (ids["product"], name))
    w("\t\t\tproductType = \"com.apple.product-type.tool\";")
    w("\t\t};")
    w("/* End PBXNativeTarget section */")
    w("")
    w("/* Begin PBXProject section */")
    w("\t\t%s /* Project object */ = {" % ids["project"])
    w("\t\t\tisa = PBXProject;")
    w("\t\t\tattributes = {")
    w("\t\t\t\tBuildIndependentTargetsInParallel = 1;")
    w("\t\t\t\tLastUpgradeCheck = %s;" % LAST_UPGRADE)
    w("\t\t\t};")
    w("\t\t\tbuildConfigurationList = %s /* Build configuration list for PBXProject \"%s\" */;"
      % (ids["proj_configs"], name))
    w("\t\t\tcompatibilityVersion = \"Xcode 14.0\";")
    w("\t\t\tdevelopmentRegion = en;")
    w("\t\t\thasScannedForEncodings = 0;")
    w("\t\t\tknownRegions = (")
    w("\t\t\t\ten,")
    w("\t\t\t\tBase,")
    w("\t\t\t);")
    w("\t\t\tmainGroup = %s;" % ids["main_group"])
    w("\t\t\tproductRefGroup = %s /* Products */;" % ids["products_group"])
    w("\t\t\tprojectDirPath = \"\";")
    w("\t\t\tprojectRoot = \"\";")
    w("\t\t\ttargets = (")
    w("\t\t\t\t%s /* %s */," % (ids["target"], name))
    w("\t\t\t);")
    w("\t\t};")
    w("/* End PBXProject section */")
    w("")
    w("/* Begin PBXSourcesBuildPhase section */")
    w("\t\t%s /* Sources */ = {" % ids["sources_phase"])
    w("\t\t\tisa = PBXSourcesBuildPhase;")
    w("\t\t\tbuildActionMask = 2147483647;")
    w("\t\t\tfiles = (")
    w("\t\t\t\t%s /* %s in Sources */," % (ids["main_build_file"], main_cpp))
    w("\t\t\t);")
    w("\t\t\trunOnlyForDeploymentPostprocessing = 0;")
    w("\t\t};")
    w("/* End PBXSourcesBuildPhase section */")
    w("")
    w("/* Begin XCBuildConfiguration section */")

    common = {
        "ALWAYS_SEARCH_USER_PATHS": "NO",
        "CLANG_CXX_LIBRARY": "libc++",
        "CODE_SIGN_IDENTITY": "-",
        "CODE_SIGN_STYLE": "Automatic",
        "GCC_C_LANGUAGE_STANDARD": "gnu17",
        "MACOSX_DEPLOYMENT_TARGET": DEPLOYMENT_TARGET,
        "SDKROOT": "macosx",
        "WARNING_CFLAGS": "-Wall",
    }
    debug = dict(common, **{
        "CLANG_CXX_LANGUAGE_STANDARD": "c++23",
        "COPY_PHASE_STRIP": "NO",
        "DEBUG_INFORMATION_FORMAT": "dwarf",
        "ENABLE_TESTABILITY": "YES",
        "GCC_OPTIMIZATION_LEVEL": "0",
        "ONLY_ACTIVE_ARCH": "YES",
    })
    release = dict(common, **{
        "CLANG_CXX_LANGUAGE_STANDARD": "c++20",
        "COPY_PHASE_STRIP": "NO",
        "DEBUG_INFORMATION_FORMAT": "\"dwarf-with-dsym\"",
    })

    def config(cid, cname, settings):
        w("\t\t%s /* %s */ = {" % (cid, cname))
        w("\t\t\tisa = XCBuildConfiguration;")
        w("\t\t\tbuildSettings = {")
        for k in sorted(settings):
            v = settings[k]
            w("\t\t\t\t%s = %s;" % (k, v if v.startswith('"') else q(v)))
        w("\t\t\t};")
        w("\t\t\tname = %s;" % cname)
        w("\t\t};")

    target_settings = {"PRODUCT_NAME": "$(TARGET_NAME)"}
    configs = sorted([
        (ids["proj_debug"], "Debug", debug),
        (ids["proj_release"], "Release", release),
        (ids["target_debug"], "Debug", target_settings),
        (ids["target_release"], "Release", target_settings),
    ])
    for cid, cname, settings in configs:
        config(cid, cname, settings)
    w("/* End XCBuildConfiguration section */")
    w("")
    w("/* Begin XCConfigurationList section */")
    for lid, kind, dbg, rel in sorted([
            (ids["proj_configs"], "PBXProject", ids["proj_debug"], ids["proj_release"]),
            (ids["target_configs"], "PBXNativeTarget", ids["target_debug"], ids["target_release"])]):
        w("\t\t%s /* Build configuration list for %s \"%s\" */ = {" % (lid, kind, name))
        w("\t\t\tisa = XCConfigurationList;")
        w("\t\t\tbuildConfigurations = (")
        w("\t\t\t\t%s /* Debug */," % dbg)
        w("\t\t\t\t%s /* Release */," % rel)
        w("\t\t\t);")
        w("\t\t\tdefaultConfigurationIsVisible = 0;")
        w("\t\t\tdefaultConfigurationName = Release;")
        w("\t\t};")
    w("/* End XCConfigurationList section */")
    w("\t};")
    w("\trootObject = %s /* Project object */;" % ids["project"])
    w("}")
    w("")

    xproj = os.path.join(pdir, name + ".xcodeproj")
    write(os.path.join(xproj, "project.pbxproj"), "\n".join(L))
    write(os.path.join(xproj, "xcshareddata", "xcschemes", name + ".xcscheme"),
          scheme(name, ids["target"]))


def scheme(name, target_id):
    ref = ("            <BuildableReference\n"
           "               BuildableIdentifier = \"primary\"\n"
           "               BlueprintIdentifier = \"%s\"\n"
           "               BuildableName = \"%s\"\n"
           "               BlueprintName = \"%s\"\n"
           "               ReferencedContainer = \"container:%s.xcodeproj\">\n"
           "            </BuildableReference>\n") % (target_id, name, name, name)
    return ("<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
            "<Scheme\n"
            "   LastUpgradeVersion = \"%s\"\n"
            "   version = \"1.7\">\n"
            "   <BuildAction\n"
            "      parallelizeBuildables = \"YES\"\n"
            "      buildImplicitDependencies = \"YES\">\n"
            "      <BuildActionEntries>\n"
            "         <BuildActionEntry\n"
            "            buildForTesting = \"YES\"\n"
            "            buildForRunning = \"YES\"\n"
            "            buildForProfiling = \"YES\"\n"
            "            buildForArchiving = \"YES\"\n"
            "            buildForAnalyzing = \"YES\">\n"
            "%s"
            "         </BuildActionEntry>\n"
            "      </BuildActionEntries>\n"
            "   </BuildAction>\n"
            "   <TestAction\n"
            "      buildConfiguration = \"Debug\"\n"
            "      selectedDebuggerIdentifier = \"Xcode.DebuggerFoundation.Debugger.LLDB\"\n"
            "      selectedLauncherIdentifier = \"Xcode.DebuggerFoundation.Launcher.LLDB\"\n"
            "      shouldUseLaunchSchemeArgsEnv = \"YES\">\n"
            "   </TestAction>\n"
            "   <LaunchAction\n"
            "      buildConfiguration = \"Debug\"\n"
            "      selectedDebuggerIdentifier = \"Xcode.DebuggerFoundation.Debugger.LLDB\"\n"
            "      selectedLauncherIdentifier = \"Xcode.DebuggerFoundation.Launcher.LLDB\"\n"
            "      launchStyle = \"0\"\n"
            "      useCustomWorkingDirectory = \"NO\"\n"
            "      ignoresPersistentStateOnLaunch = \"NO\"\n"
            "      debugDocumentVersioning = \"YES\"\n"
            "      debugServiceExtension = \"internal\"\n"
            "      allowLocationSimulation = \"YES\">\n"
            "      <BuildableProductRunnable\n"
            "         runnableDebuggingMode = \"0\">\n"
            "%s"
            "      </BuildableProductRunnable>\n"
            "   </LaunchAction>\n"
            "   <ProfileAction\n"
            "      buildConfiguration = \"Release\"\n"
            "      shouldUseLaunchSchemeArgsEnv = \"YES\"\n"
            "      savedToolIdentifier = \"\"\n"
            "      useCustomWorkingDirectory = \"NO\"\n"
            "      debugDocumentVersioning = \"YES\">\n"
            "      <BuildableProductRunnable\n"
            "         runnableDebuggingMode = \"0\">\n"
            "%s"
            "      </BuildableProductRunnable>\n"
            "   </ProfileAction>\n"
            "   <AnalyzeAction\n"
            "      buildConfiguration = \"Debug\">\n"
            "   </AnalyzeAction>\n"
            "   <ArchiveAction\n"
            "      buildConfiguration = \"Release\"\n"
            "      revealArchiveInOrganizer = \"YES\">\n"
            "   </ArchiveAction>\n"
            "</Scheme>\n") % (LAST_UPGRADE, ref.replace("            ", "               ", 0),
                              ref, ref)


def make_workspace(names):
    lines = ['<?xml version="1.0" encoding="UTF-8"?>', '<Workspace', '   version = "1.0">']
    for n in names:
        lines += ['   <FileRef', '      location = "group:%s/%s.xcodeproj">' % (n, n), '   </FileRef>']
    lines += ['</Workspace>', '']
    write(os.path.join(ROOT, "ModernCpp.xcworkspace", "contents.xcworkspacedata"), "\n".join(lines))


def main():
    names = projects()
    for n in names:
        make_project(n)
    make_workspace(names)
    print("%d Xcode projects up to date" % len(names))


if __name__ == "__main__":
    main()

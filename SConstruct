#!/usr/bin/env python
import os
import sys

env = SConscript("godot-cpp/SConstruct")

env.Append(CPPPATH=["src/"])
sources = Glob("src/*.cpp") + Glob("src/framewatch/*.cpp")

# Build a shared library (.dll on Windows) directly into demo/bin/
library = env.SharedLibrary(
    "demo/bin/framewatch{}{}".format(env["suffix"], env["SHLIBSUFFIX"]),
    source=sources,
)

Default(library)
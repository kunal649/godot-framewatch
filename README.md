## Building SDK

### Prerequisites
- C/C++ Compiler (gcc/g++/msvc)
- SCons build tool and python

Note: SDK can be built for Windows x86_64 only. 

### Compiling 

1. Clone this repo.
2. Restore submodule : ```git submodule update --init --recursive```
3. Build GDExtension Library
```scons platform=windows target=template_debug compiledb=yes```

_Verification_ : Confirm demo\bin\framewatch.windows.template_debug.x86_64.dll exists and SCons exits with scons: done building targets.

.......................................................................................................In development stage......................................................................................................................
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

## Run the hitch stress demo

The demo starts with 600 rotating 3D objects. Use **Add 300 objects** to increase
the rendering and per-frame transform workload, or **Toggle motion** to compare
against a mostly idle scene. Framewatch reports hitches above 33.3 ms in Godot's
Output panel.

1. Build the Windows debug extension from the repository root:
   ```powershell
   scons platform=windows target=template_debug
   ```
2. Open `demo/project.godot` in Godot, or run this from the repository root if
   the Godot executable is on `PATH`:
   ```powershell
   godot --path demo --editor
   ```
3. Press **F6** to run the open demo scene or **F5** to run the project.

The scene loads `demo/bin/framewatch.gdextension` at startup and instantiates the
registered `Framewatch` node. Confirm `FrameWatch Initialized` appears in the
Output panel, then add objects and watch for `HITCH` messages. The extension
descriptor currently points to the Windows x86_64 debug DLL.

..........................................................In development stage.............................................................

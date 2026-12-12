# OpenGL loader (flextGL)

ember uses flextGL (https://github.com/ginkgo/flextGL) to generate its OpenGL loader and extensions. It is an optional git submodule (`src/thirdparty/flextGL`, see `.gitmodules`). The generated files are checked in under `src/flextGL/` for an **OpenGL 4.1 Core** context, so a normal build does not need the generator.

Regenerate only to change the GL profile (for example a different version or extension set). The generated output goes to `src/flextGL/` (not read-only; the submodule under `src/thirdparty/` still is). Don't format the generated files. Do this only when asked.

## Steps (macOS)
1. Fetch the submodule: `git submodule update --init --recursive`.
2. Change into the flextGL submodule: `cd src/thirdparty/flextGL`. (The original note said `tools\flextGL`, which is the old path in `.gitmodules`' section name; the current path is `src/thirdparty/flextGL`. Verify it exists.)
3. Install python3 and glfw: `brew install python3 glfw`.
4. Upgrade the pip tools: `pip3 install --upgrade pip setuptools wheel`.
5. Install the wheezy template engine: `pip3 install wheezy.template`.
6. From the flextGL directory run the generator, with the profile file you want (here GL 4.1 core):
   `python3 flextGLgen.py -T glfw3 -D ../../flextGL/ profiles/gl41_core.txt`
   (The original used `-D ../../src/flextGL/` from a `tools/flextGL` checkout; adjust the relative path so output lands in the repo's `src/flextGL/`.)
7. Review the diff of `src/flextGL/` and rebuild.

# OpenGL loader (glad)

ember loads OpenGL with glad (https://github.com/Dav1dde/glad, the 0.1.x "glad1" generator), installed by vcpkg. There is nothing to generate or check in, and no script to run.

- `vcpkg.json` asks for `{ "name": "glad", "features": [ "gl-api-41" ] }`. vcpkg generates the loader for OpenGL 4.1 when CMake configures. Change the feature (for example `gl-api-33`) to change the version.
- CMake: `find_package( glad CONFIG REQUIRED )` in the top-level `CMakeLists.txt`, and `glad::glad` is linked by the `ember` target in `src/CMakeLists.txt`.
- Code: `#include <glad/glad.h>` (done in `core/EmberPlatform.h`, before the GLFW header). `RenderSystem::VInitialize` calls `gladLoadGLLoader( glfwGetProcAddress )` once the window's context is current.
- The version and profile the window asks for are `EMBER_GL_VERSION_MAJOR`, `EMBER_GL_VERSION_MINOR` and `EMBER_GL_CORE_PROFILE` in `core/EmberPlatform.h`. Keep them in step with the vcpkg feature.
- The vcpkg glad port generates the **compatibility** profile headers by default. The context ember creates is still 4.1 core, so legacy functions in the header would be null at run time; do not call them. A core-only header needs a custom triplet or overlay port with `GLAD_PROFILE` set to `core`.
- macOS caps at OpenGL 4.1.

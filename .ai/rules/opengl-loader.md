# OpenGL loader

vcpkg generates glad 0.1.x (glad1) from the manifest's `gl-api-41` feature. No generated loader files or generation script belong in the repository.

- Root CMake finds `glad`; `src/CMakeLists.txt` links `glad::glad`.
- `core/EmberPlatform.h` includes `<glad/glad.h>` before GLFW. `RenderSystem::VInitialize()` calls `gladLoadGLLoader` through `glfwGetProcAddress` after the context is current.
- Keep the manifest feature aligned with `EMBER_GL_VERSION_MAJOR`, `EMBER_GL_VERSION_MINOR` and `EMBER_GL_CORE_PROFILE` (currently 4.1 core). macOS caps at 4.1.
- vcpkg generates compatibility-profile headers by default, but ember creates a core context: do not call legacy functions. Core-only headers require an overlay port/custom triplet with `GLAD_PROFILE=core`.

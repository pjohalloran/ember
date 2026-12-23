# Linux and Windows virtual machines on a Mac

CI (`.github/workflows/ci.yml`) already builds ember on x64 Linux, Windows and macOS for every push and pull request. Use a VM only to debug a failure interactively. Both VMs below are ARM64 on Apple Silicon with weak GPU support: fine for building and running tests, not for judging rendering. Real rendering checks need native hardware.

Nothing here is scripted on purpose: a VM is built once and kept.

## Linux: Lima (Ubuntu)
```bash
brew install lima
limactl start template://ubuntu    # a couple of minutes
limactl shell ubuntu
```
Lima mounts your home folder read-only by default. For ember, either clone the repo inside the VM, or edit the instance (`limactl edit ubuntu`) to make the ember folder writable. Do not build into the macOS-mounted `build/` folder: use a separate clone inside the VM.

Inside the VM, follow `.ai/rules/build-and-test.md` ("Linux"): run `scripts/unix/setup.sh`, set `VCPKG_ROOT`, then `scripts/unix/build.sh linux-ninja`. Ubuntu 22.04 ships a CMake that is too old (3.22), so use the `ubuntu` template's current LTS or install a newer CMake.

CLion can use the VM as a remote toolchain over SSH (Settings > Build, Execution, Deployment > Toolchains > Remote Host). Lima prints the SSH config path with `limactl list --format '{{.SSHConfigFile}}'`.

## Windows: UTM (Windows 11 ARM)
1. `brew install --cask utm`.
2. Download the Windows 11 ARM64 ISO from Microsoft (manual download and license acceptance; it cannot be automated).
3. In UTM: Create a New Virtual Machine > Virtualize > Windows, pick the ISO, tick the option to install the Windows guest tools and drivers, then follow the wizard (suggested: 4+ cores, 8+ GB RAM, 80+ GB disk).
4. Install Visual Studio 2022 Community with "Desktop development with C++", "C++ CMake tools for Windows" and the English language pack, plus Git.
5. Clone vcpkg in full (not shallow) and set `VCPKG_ROOT` as a user environment variable. Clone ember inside the VM and follow the "Visual Studio (Windows)" section of `.ai/rules/build-and-test.md` (`scripts\windows\vs.bat`).

On an ARM PC the `windows-vs` preset builds ARM64, while CI builds x64, so a failure that only shows in CI may not reproduce in the VM.

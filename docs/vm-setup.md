# Linux and Windows VMs on a Mac

CI already covers builds/tests on Linux, Windows and macOS. These optional, manually configured VM workflows are **untested**; use them for interactive diagnostics, not rendering verification. On Apple Silicon they use ARM64, while recorded Windows/Linux CI uses x64, so failures may differ. Check rendering on native hardware.

Keep an independent checkout and build directory inside each VM; never reuse macOS build output.

## Linux: Lima/Ubuntu

```sh
brew install lima
limactl start template://ubuntu
limactl shell ubuntu
```

Clone ember inside the VM, run `scripts/unix/setup.sh`, set `VCPKG_ROOT`, then `scripts/unix/test.sh linux-ninja debug`. Follow the [build guide](../.ai/rules/build-and-test.md#windows-and-linux) for packages/CMake requirements.

Optional CLion remote toolchain: Settings > Build, Execution, Deployment > Toolchains > Remote Host. Obtain Lima's SSH configuration with `limactl list --format '{{.SSHConfigFile}}'`.

## Windows: UTM/Windows 11 ARM

1. Install UTM: `brew install --cask utm`; obtain the Windows 11 ARM64 ISO manually from Microsoft.
2. Create a virtualized Windows VM from the ISO, with guest tools/drivers. Suggested resources: 4+ cores, 8+ GB RAM, 80+ GB disk.
3. Install Git and the Visual Studio 2022 components in the [build guide](../.ai/rules/build-and-test.md#windows-and-linux).
4. Clone ember inside the VM. Run `scripts\windows\setup.bat`, persist its `VCPKG_ROOT` setting, restart the terminal/IDE, then use `scripts\windows\vs.bat`.

The `windows-vs` preset targets ARM64 on this guest; that configuration remains **untested**.

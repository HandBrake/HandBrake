# AGENTS.md

Guidance for AI coding agents working in the HandBrake repository.

HandBrake is a GPLv2 video transcoder for Windows, macOS and Linux. A shared C library (`libhb`) does the work; a CLI and three separate native GUIs sit on top of it.

## Read first

- [SECURITY.md](SECURITY.md): **review it before any security review, vulnerability triage, crash investigation or hardening work.** See [Security](#security).
- [CONTRIBUTING.md](CONTRIBUTING.md) and the [contributing guide](https://handbrake.fr/docs/en/latest/contributing/contribute.html).
- [Pull request template](.github/PULL_REQUEST_TEMPLATE.md): use it for every pull request.
- [CODE_OF_CONDUCT.md](CODE_OF_CONDUCT.md).

## Repository structure

| Path | Contents |
| --- | --- |
| `libhb/` | Core library (C): scanning, decoding, filters, encoders, muxing, presets, JSON API |
| `libhb/handbrake/` | `libhb` headers |
| `libhb/templates/` | Bit-depth templated filter code, `#include`d by `.c` files |
| `libhb/platform/macosx/` | macOS-specific C, Objective-C and Metal code |
| `test/` | **HandBrakeCLI source** (`test.c`). Despite the name, this is not a test suite |
| `win/CS/` | Windows GUI (C#, WPF, .NET). Solution: `HandBrake.sln` |
| `macosx/` | macOS GUI (Objective-C), `HandBrakeKit`, XPC service and `HandBrakeKitTests` |
| `gtk/` | Linux GUI (C, GTK 4) |
| `preset/` | Built-in and default preset JSON |
| `contrib/` | Third-party libraries: download definitions (`module.defs`) and HandBrake patches |
| `make/`, `configure` | Custom Python and GNU Make build system |
| `pkg/` | Packaging for each platform, including Flatpak |
| `scripts/` | Preset generation, toolchain and translation helpers |
| `.github/` | CI workflows, issue and pull request templates |

Windows GUI projects:

- `HandBrakeWPF`: views, view models and services
- `HandBrake.Interop`: P/Invoke and JSON models for `libhb`
- `HandBrake.Worker`: separate process for running scans and encodes
- `HandBrake.App.Core`: shared utilities and models
- `HandBrake.Nsis.Installer`: installer scripts

## Building and testing

Follow the official build guides for dependencies, toolchains and full instructions:

- [Windows](https://handbrake.fr/docs/en/latest/developer/build-windows.html)
- [macOS](https://handbrake.fr/docs/en/latest/developer/build-mac.html)
- [Linux](https://handbrake.fr/docs/en/latest/developer/build-linux.html)
- [BSD](https://handbrake.fr/docs/en/latest/developer/build-bsd.html)

The CI workflows in [.github/workflows](.github/workflows) show the `configure` flags that CI uses. The commands below are a quick reference only.

### libhb and CLI

```sh
./configure --launch-jobs=0 --launch        # output goes to build/
./configure --force --launch-jobs=0 --launch  # overwrite an existing configuration
```

- Linux builds the GTK GUI by default. Use `--disable-gtk` for CLI only.
- Windows `libhb` and CLI are cross-compiled with MinGW-w64 (CI does this on Ubuntu). They are not built with MSVC. See [windows.yml](.github/workflows/windows.yml).
- macOS needs Xcode. Use `--disable-xcode` for CLI only. See [mac.yml](.github/workflows/mac.yml).
- A full build downloads and compiles the `contrib` libraries, so it is slow.

### Windows GUI

```powershell
dotnet build win\CS\HandBrake.sln
```

This compiles without `hb.dll`, but running the app needs one in the output folder (for example, `win\CS\HandBrakeWPF\bin\Debug`). Cross-compile it, or take it from the [development snapshot builds](https://github.com/HandBrake/handbrake-snapshots/). Installer packaging uses [build.xml](win/CS/build.xml) and needs NSIS.

### Testing

- There is no repository-wide unit test suite. CI mainly verifies that each platform builds.
- macOS has XCTest tests in `macosx/HandBrakeKitTests`.
- For `libhb` changes, build and run HandBrakeCLI against a sample source and check the output and activity log.
- State exactly what you ran and what you could not test. Do not claim a platform was tested if it was not.

## Making changes

- Keep changes small and focused. Avoid unrelated refactoring or reformatting.
- **Changes to `libhb` APIs or JSON can affect every client.** Check the CLI (`test/test.c`), Windows (`HandBrake.Interop`, `HandBrakeWPF`), macOS (`HandBrakeKit`) and Linux (`gtk/src`).
- **New source files:**
  - `libhb/*.c`: picked up automatically.
  - `gtk/src`: add to `gtk/src/meson.build`.
  - `macosx`: add to the Xcode project.
  - `win/CS`: SDK-style projects include them automatically.
- **Presets:**
  - `libhb/handbrake/preset_builtin.h` is generated. Do not edit it by hand.
  - After changing `preset/`, run `scripts/build-presets.sh` (needs `sh` and Python) and commit the regenerated header. The build does not do this for you.
  - If the preset format changes, bump the version in `preset/preset_builtin.list` and add an upgrade step to `preset_import()` in `libhb/preset.c`.
- **Third-party code:** `contrib` sources are downloaded at build time. Change them with patch files in `contrib/<library>/`, and keep download URLs and SHA-256 hashes in `module.defs` accurate.
- **NuGet packages:** `HandBrakeWPF` uses a lock file. Commit `packages.lock.json` changes along with dependency changes.
- Do not edit [NEWS.markdown](NEWS.markdown) unless asked.

### Translations

See [TRANSLATION.markdown](TRANSLATION.markdown). **Do not use AI or machine translation.**

### UI strings

- Edit English source strings only.
- Windows: `win/CS/HandBrakeWPF/Properties/Resources.resx` and `ResourcesTooltips.resx`. Keep the matching `.Designer.cs` file in step.
- Linux: list new files containing translatable strings in `gtk/po/POTFILES.in`.

## Code style

Match the surrounding file.

- C (`libhb`): 4 spaces, braces on their own lines, `snake_case`, `hb_` prefix for public symbols.
- C#: follow [win/CS/.editorconfig](win/CS/.editorconfig). Prefer explicit types to `var`, qualify members with `this.`, and place `using` directives inside the namespace.
- Include the licence header used by neighbouring files in new source files.
- All code must be compatible with GPLv2. Do not copy code with an incompatible or unknown licence.

## Commits and pull requests

- Prefix commit subjects with the area, for example `libhb:`, `WinGui:`, `MacGui:`, `LinGui:`, `CLI:`, `contrib:` or `actions:`.
- Commits in pull requests must be GPG signed. Do not disable or bypass signing.
- A pull request needs a linked issue **and** a discussion showing that the HandBrake team accepted the change. An open issue is not acceptance. Tell the user if this is missing.
- AI use must be disclosed in the pull request. Fill in the "AI usage" section truthfully.
- The human contributor must understand, test and be able to explain every change. Do not tick checkboxes or assert testing on their behalf without confirmation.
- Do not commit, push, or open or comment on issues and pull requests unless the user asks.

## Security

Read [SECURITY.md](SECURITY.md) for the current policy and supported versions. In particular:

- A security report requires a **verified exploit** demonstrating real harm. Scanner, static analyser, fuzzer or AI output is not enough, and neither is a crash or a theoretical risk.
- Do not describe an unverified finding as a vulnerability.
- Never put details of a verified exploit in a public issue, pull request, commit message or chat. The user should report it privately with "Report a vulnerability" on the repository's Security tab.
- Crashes without a verified exploit are ordinary bugs for the public issue tracker. Hardening pull requests with no negative consequences are welcome.
- Report third-party library vulnerabilities upstream, unless the exploit is specific to how HandBrake uses, builds or patches the library.

Treat media files, subtitles, presets, queue files and disc structures as untrusted input. Validate sizes, indexes and allocations when parsing them.

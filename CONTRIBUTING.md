# Contributing to Ymir

You can contribute to the project by:
- Reporting bugs
- Requesting features or improvements
- Proposing pull requests

The sections below explain how each of them work.

## Reporting bugs

Before reporting bugs, make sure you also test the [latest rolling build](https://github.com/ymir-emu/Ymir/releases) -- there's a chance the bug might've been already fixed.
Also refer to the [troubleshooting guide](TROUBLESHOOTING.md) for further instructions that might solve the issue.

Make sure to test the game with the recommended or accurate presets -- go to **Settings > Tweaks** and click the **Recommended** or **Best compatibility/accuracy** buttons in all sections. Specifically:
- SH-2 clock ratio **must be** at 100% and CD read speed **must be** at 2x. Users reporting issues where these options are not at the default settings will be asked to retry with the defaults.
- Graphics issues that only occur with the **Deinterlace video** or **Transparent meshes** must be reported as such.
- Games that are fixed by enabling **Emulate SH-2 cache**, tuning **Emulation step granularity** or enabling **Use low level CD Block emulation** should be reported in the [compatibility list](https://docs.google.com/spreadsheets/d/1SLZzL9LelSlpEmTKy8cjaQnE7mew2uW1rfCgcekO58Q/edit?usp=sharing) instead. They might be added to the internal database if this is the only way they will work.
- Any threading issues should be reported in the dedicated issues. Threaded VDP2 and deinterlacing never cause issues, but threaded VDP1 and SCSP might.

If the bug persists, check that it hasn't already been reported by searching through the [Issues](https://github.com/ymir-emu/Ymir/issues). If you can't find an existing report, open a new one and provide the following information:
- Ymir version(s) tested (go to **Help > About** and click **Copy version**)
- The full set of tweakable options (go to **Settings > Tweaks** and click **Copy to clipboard** under the blue box. You can paste this directly in GitHub issues to get a nicely-formatted list)
- Game name/title, if the bug is specific to a game
- Game disc image format (CUE + single BIN, CUE + multiple BINs, MAME CHD, etc.)
- Instructions for reproducing the bug
- Expected vs. actual behavior, with screenshots/videos if applicable
- If the error occurs at a late stage in the game, provide a save/backup file and instructions to reach the point
  - Save states can be provided for difficult to execute actions such as complex fighting game combos
    - If you provide a save state from a rolling build, you must include the emulator version used to generate it

Additional information you can provide that might help identify the issue faster:
- Emulation settings/tweaks (open **Settings > Tweaks** and click **Copy to clipboard**)
- Last known working version, if you tested multiple versions and found one that works
- Output from other emulators (preferably Mednafen), or ideally output from a real Sega Saturn console
- Operating system, CPU (SSE2/AVX2/ARM), GPU for problems that affect the application as a whole (e.g. Ymir itself freezes, crashes, fails to start, etc.)

The more details, the easier it is to find and fix a bug. Don't go overboard, though! Keep it simple and straight to the point.

## Requesting features or improvements

As with bugs, make sure the feature hasn't been already requested by searching existing [Issues](https://github.com/ymir-emu/Ymir/issues).

The issue should explain what you want to see added or improved in Ymir. Provide examples, screenshots or links to other emulators or applications for inspiration.

## Proposing pull requests

Pull requests must explain what they're proposing and the rationale behind changes. Provide links to existing bugs they fix or features they implement if applicable.

Code contributions must follow the code standards and formatting guidelines described below.

### AI usage guidelines

Ymir's code is, to the author's knowledge, entirely human-written. AI has only been used to acquire knowledge by researching topics relevant but external to the codebase (such as Direct3D 12) and summarizing/clarifying Sega Saturn documentation, infamous for its awkward wording. All knowledge has been double-checked against original sources to ensure accuracy.

We used to have a strict usage guideline that allowed light AI usage without letting it run the show, but that was clearly too permissive. So, from now on, the following rules apply.

We do not accept any work that had AI assistance from [Large Language Models](https://en.wikipedia.org/wiki/Large_language_model), [image diffusion models](https://en.wikipedia.org/wiki/Diffusion_model) or other similar technologies in any way, shape or form at any point of the development process. This rule applies to *any* form of AI assistance using any tools or methods, including, but not limited to:
- Conversational code generation, such as asking ChatGPT, Claude, Gemini and others to produce code snippets.
- Any usage of coding assistants integrated in IDEs such as in Cursor.dev, Jetbrains's IDEs, Visual Studio, VS Code, Zed and similar.
- Any amount of agentic coding with Claude Code, OpenAI Codex, OpenCode or others.
- Feeding Ymir's source code to an LLM for any reason.

Pull requests found or suspected to be made with such tools or methods will be closed. Dishonesty will result in a ban from the repository.

Using AI tools for acquiring **external** knowledge (i.e. **not Ymir**) as stated in the first paragraph is fine, as long as **you**, the **human**, actually learn about whatever topic you're asking and do your due diligence to verify the accuracy against original sources and documentation. If you want to learn about Ymir, you, the human, will have to deep dive into its source code like any software developer would before LLMs were unleashed upon this world. We trust that you will follow through with this promise.

Please [read this carefully](https://codeberg.org/ethical-foss/open-slopware/src/branch/main/why_not_llms.md). There should be no situation where AI tools are *needed* -- we've made wonderful discoveries and built all the amazing technology that led to this day without their help, and we can continue to do so without "missing out" on whatever gains are promised.

### Library usage guidelines

See the comments at the top of [vendor/CMakeLists.txt](/vendor/CMakeLists.txt) for general rules on how to include external libraries to the project. The most important aspect to keep in mind is that it should be easy to compile the project in all platforms without requiring additional (manual) steps. See [COMPILING.md](/COMPILING.md) for the current build instructions -- you'll notice that in every platform all you need is a few system dependencies, a C++ compiler, Ninja (optional but ideal) and CMake, nothing else.

Ymir's dependencies come as [vcpkg](https://github.com/microsoft/vcpkg) ports or live under the `vendor/` directory as submodules or source trees. vcpkg should be preferred for complex dependencies, **except for** `ymir-core` which is deliberately configured to *not* use it to ensure Ymir's emulation core can be easily used as a vendored library in other C++ projects.

### Architectural guidelines

The project uses the following directory structure for its CMake targets:
- `apps/`: Applications - targets that produce an executable binary
- `libs/`: Libraries - targets that produce a linkable static or dynamic library
- `tests/`: Tests - unit tests, integration tests, end-to-end tests, etc. (typically executable targets)

Ymir **strongly** separates frontend and backend concerns in different CMake targets. `ymir-core` represents the primary backend target in the project, dealing **exclusively** with Sega Saturn emulation and providing *platform-agnostic* input, output and control interfaces. The primary frontend target is `ymir-sdl3` which uses the emulation core and implements a user interface based on SDL3 and ImGui.

For this reason, frontend libraries like SDL3, Qt, ImGui, GLFW, SFML and similar **MUST NOT** be included in `ymir-core`, because this makes it harder (if not impossible) to port the emulation core to other systems.

Many other targets exist in the project, the majority of which are frontends.

Middleware targets could potentially exist if there is demand for them. One such example would be a frontend commons target providing common functionality for multiple frontends such as debugging features, an input system or even just basic filesystem management.

### Coding guidelines

Avoid static initializers and global objects. These should only be used for process-wide features, usually dealing directly with operating system functionality such as controlling the mouse cursor or managing virtual memory.
Ymir puts everything into objects for a good reason - you can run multiple emulator cores in a single process for advanced features like parallel frame search or reuse components to create a VDP debugger with an independent VDP renderer, for example.

Do use classes and light OOP. Prefer composition over inheritance and avoid `virtual` functions if possible, especially in hot paths.
Avoid tightly coupling objects - use callbacks, interfaces or similar forms of indirection.

Avoid exceptions as much as possible. Errors can be expressed as return values.

Keep emulation and frontend code separated. As explained in the architectural guidelines, the core does not have to concern itself with frontend logic except for supporting code. This allows the core to be ported to as many systems as possible.
OS-specific features (such as graphics APIs, virtual memory management or synchronization primitives) may be used in the core library if they offer better performance or more features than the standard C++ library equivalents.

Put emulator types under the `ymir` namespace, preferably nested in its component namespace (e.g. `ymir::vdp` for all VDP types). Use further nesting to avoid name clashes or group related functionality if necessary.

Prefer the `class` keyword for objects with complex behavior and `struct` for POD types.

Prefer `enum class`/`enum struct` over plain `enum`s. If you need to define bitfields, use the [bitmask_enum.hpp](/libs/ymir-core/include/ymir/util/bitmask_enum.hpp) helper.
If you use plain `enum`s, prefix every entry with a common name or put them in a namespace or empty struct to avoid name clashes.

Do use and extend existing utility classes throughout the code base. Utility types in [ymir-core](/libs/ymir-core/include/ymir/util) are also available in library consumers such as the SDL3 frontend app.

Do use Ymir's [core types](/libs/ymir-core/include/ymir/core/types.hpp) (`uint8..64` and `sint8..64`). Prefer these sized ints if the values are known to have a specific bit width.

Do write comments explaining complex implementations (the "why") and to separate logical chunks of code for clarity. Line separators should extend to 80 columns.

Do write Doxygen documentation blocks using triple-slash comments (`///`) or double-asterisk multiline blocks (`/** ... */`) and at-directives (`@brief`, `@param[in,out]`, `@return`, etc.).

In hot code paths, performance trumps clean code. Use all tricks under your sleeve, but don't abuse undefined or compiler-specific behavior.
Intrinsics and OS-specific functions are OK, relying on member function pointer layouts of a particular compiler is not.

Keep in mind Ymir compiles with MSVC, GCC and Clang on Windows, Linux, macOS and FreeBSD.
If you rely on OS-specific behavior, you should implemented equivalent versions for all of these OSes and/or provide a generic fallback implementation relying on the standard C++ library.
See [util/event.cpp](/libs/ymir-core/src/ymir/util/event.cpp) for an example that covers all bases - Windows, Linux, macOS, FreeBSD and a generic implementation.

Accuracy trumps performance, unless it comes at a high cost for little benefit. If the accurate option is too expensive, provide runtime configuration and generate separate code paths for both options.
See [saturn.hpp](/libs/ymir-core/include/ymir/sys/saturn.hpp) (`m_runFrameFn` and other function pointers), [sh2.hpp](/libs/ymir-core/include/ymir/hw/sh2/sh2.hpp) (`template <bool debug>`) and [scsp.hpp](/libs/ymir-core/include/ymir/hw/scsp/scsp.hpp) (`OnSlotTickEvent`, `OnSampleTickEvent`, `OnTransitionalTickEvent`) for examples.

Any changes to the current hot code paths (SH2 interpreter, SCU DSP, VDP1+VDP2 software renderer, SCSP and its DSP) must be benchmarked to ensure no performance regressions. Use a profiler to check if your code negatively affected the hotspots.

Adhere to the code formatting rules. Use `clang-format` to format the code.

When adding new dependencies to `ymir-core`, **never** use vcpkg ports; always use Git submodules or source trees under [vendor/](/vendor). This allows the repository to be added as subproject in other CMake projects.
Other targets may use vcpkg ports, but Git submodules (or FetchContent) is preferred.
If cloning submodules, use HTTPS, not SSH, as some build pipelines won't be able to clone GitHub repos without an SSH key.
Make a custom CMakeLists.txt if the dependency's own file doesn't behave well as a dependency or if you only need a subset of functionality from the library.
See existing vendored dependencies for examples and the comments in [vendor/CMakeLists.txt](/vendor/CMakeLists.txt) for more details.

### Code formatting/style

The project includes a [`.clang-format`](/.clang-format) settings file which applies to all C/C++ code (except for vendored dependencies).
Make sure to run your IDE's automatic code formatting or run `clang-format` on all modified files.

### Naming conventions

- All source file names must use `lower_snake_case`. We use `.cpp` for C++ source files and `.hpp` for C++ header files. C source/header files must use the `.c`/`.h` extensions.
- All class, struct and enum names must use `PascalCase`.
  - Abstract classes that represent interfaces must be prefixed with a capital `I`. For example, `IBackupMemory`.
- All functions must use `PascalCase` (both free and member functions), except for frequently-used utility functions such as `bit::extract` which uses `lower_snake_case` like C++ library functions.
- Local variables must use `camelCase`.
- Template type parameters must be either single-letter capitals like `T` or `U` if they represent an unspecified/unconstrained generic type or use `PascalCase` prefixed with capital `T`, such as `TTemplateType`.
- Template non-type parameters must use `camelCase`.
- Concepts must prefer `lower_snake_case`, but may also use `PascalCase`, whichever feels more appropriate in context.
- Public class/struct fields in POD types must use `camelCase`.
- Public class/struct fields which change the object's behavior must use `PascalCase`, such as `Open` in GUI window types.
- Protected and private fields must use `camelCase` prefixed with `m_`, such as `m_someField`.
- Static fields must use `camelCase` prefixed with `s_`, such as `s_someStaticField`.
- Global objects (if used) must be prefixed with `g_` and  use `camelCase`, such as `g_someGlobal`.
- `constexpr` constants must be prefixed with `k` and use `PascalCase`, such as `kSomeConstant`.
- Capitalization of acronyms such as VDP2, SCU, SCSP:
  - Must be preserved in `PascalCase`, as in `IVDP2Renderer`
  - Must be switched to all-lowercase if starting a `camelCase` name, as in `vdp2Renderer`
    - May be preserved if the name has a prefix, such as `m_VDP2Renderer`
  - Must remain all-uppercase if in the middle or the end of a `camelCase` name, as in `softwareVDP2Renderer`
  - Must be switched to all-lowercase for filenames, as in `vdp2.cpp`
- Avoid excessive abbreviation. Only use well-known abbreviations such as `num` or `calc`.
  - Also avoid excessive verbosity. `numberOfElementsInList` is bad; `numListElems` is good; `listSize` is better.
- Follow original documentation naming conventions for Saturn components: VDP1, VDP2, SCSP, SCU, etc.
  - The same applies to external components such as the SH-2 and MC68EC000 CPUs. The two main CPUs are referred to as MSH2 and SSH2 in Ymir, abbreviating Hitachi/Renesas's naming conventions and following names seen in datasheets.

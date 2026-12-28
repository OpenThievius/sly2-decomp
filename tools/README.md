# `tools/`: local toolchain (not tracked)

`../setup.sh` installs what is here, except Sony's 991111b compiler ([docs/TOOLCHAIN.md](../docs/TOOLCHAIN.md)). Git ignores this folder except this README.

| Path | What |
| :--- | :--- |
| `compilers/` | SN EE-GCC 2.95.3 build 1.36 and Sony's ee-gcc 2.9 builds |
| `ps2eeas/` | SN's assembler (`Ps2EeAs.exe`, pinned SHA-256), the build's one-byte-patched `Ps2EeAs-loop5.exe` and the optional native build |
| `wibo` | runs the Windows tools |
| `objdiff/` | objdiff, for the reports |
| `binutils-mips-ps2-decompals` | R5900 binutils (assembler, linker, objcopy), pinned release |

No game data or proprietary tools are stored in the repository.

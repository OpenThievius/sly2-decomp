#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# setup.sh --sly2 <SCUS_973.16> [--sly1 <SCUS_971.98>]: put the executables extracted from your own discs into
# work/elf/ after checking their SHA-1, create .venv, download the R5900 binutils into tools/ (pinned SHA-256) and report
# what else is missing. Then `make elf` rebuilds and verifies the executable image.
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")"

SLY2_SHA1=$(cut -d' ' -f1 config/us/checksum.sha1)
SLY1_SHA1=57dc305db57932ad3f1122966cdb695d2e62a47a

install_executable() {
  local source=$1 name=$2 expected=$3
  [[ -f $source ]] || { echo "error: $source not found" >&2; exit 1; }
  local actual
  actual=$(shasum "$source" | cut -d' ' -f1)
  if [[ $actual != "$expected" ]]; then
    echo "error: $source has sha1 $actual, expected $expected (the USA release)" >&2
    exit 1
  fi
  mkdir -p work/elf
  cp "$source" "work/elf/$name"
  echo "ok: work/elf/$name"
}

while (($#)); do
  case $1 in
    --sly2) install_executable "$2" SCUS_973.16 "$SLY2_SHA1"; shift 2 ;;
    --sly1) install_executable "$2" SCUS_971.98 "$SLY1_SHA1"; shift 2 ;;
    *) echo "usage: $0 --sly2 <SCUS_973.16> [--sly1 <SCUS_971.98>]" >&2; exit 2 ;;
  esac
done

install_binutils() {
  local version=v0.10 archive sha256
  case "$(uname -s)-$(uname -m)" in
    Linux-x86_64) archive=binutils-mips-ps2-decompals-linux-x86-64.tar.gz
                  sha256=9fe31ea3ee1a37536f9f0e2e12c668e7c3cb99e59f5154bd2f1fc4762473094c ;;
    Darwin-arm64) archive=binutils-mips-ps2-decompals-macos-arm64.tar.gz
                  sha256=948cc736e01b2c135168caabfb616f6ed8efe89f1dad1ed8ef1ca74acb1b742c ;;
    *) echo "no prebuilt R5900 binutils for $(uname -sm); use Linux x86-64 (WSL, Docker) or macOS arm64" >&2; exit 1 ;;
  esac
  [[ -x tools/binutils-mips-ps2-decompals/mips-ps2-decompals-as ]] && return
  mkdir -p tools/binutils-mips-ps2-decompals
  curl -fsSL -o "tools/$archive" "https://github.com/decompals/binutils-mips-ps2-decompals/releases/download/$version/$archive"
  echo "$sha256  tools/$archive" | shasum -a 256 -c - || { rm -f "tools/$archive"; exit 1; }
  tar -xzf "tools/$archive" -C tools/binutils-mips-ps2-decompals
  rm -f "tools/$archive"
  echo "ok: tools/binutils-mips-ps2-decompals"
}

install_compiler() {
  local sha256=3b6ae6897229ad005aaf1b0afaa1f3cb46e74b4c21a42e01130c07c0c598067f wibo wibo_sha256
  case "$(uname -s)-$(uname -m)" in
    Linux-x86_64) wibo=wibo-i686; wibo_sha256=2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304 ;;
    Darwin-*)     wibo=wibo-macos; wibo_sha256=2b3000ef6a7a490c24ccd71967735ae0005e218922e51806cca1b8d77fd3cf7c ;;
    *) echo "no wibo for $(uname -sm)" >&2; exit 1 ;;
  esac
  if [[ ! -x tools/wibo ]]; then
    curl -fsSL -o tools/wibo "https://github.com/decompals/wibo/releases/download/1.2.0/$wibo"
    echo "$wibo_sha256  tools/wibo" | shasum -a 256 -c - || { rm -f tools/wibo; exit 1; }
    chmod +x tools/wibo
    echo "ok: tools/wibo"
  fi
  if [[ ! -f tools/compilers/ee-gcc2.95.3-136/bin/ee-gcc.exe ]]; then
    mkdir -p tools/compilers/ee-gcc2.95.3-136
    curl -fsSL -o tools/ee-gcc2.95.3-136.tar.gz "https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.95.3-136.tar.gz"
    echo "$sha256  tools/ee-gcc2.95.3-136.tar.gz" | shasum -a 256 -c - || { rm -f tools/ee-gcc2.95.3-136.tar.gz; exit 1; }
    tar -xzf tools/ee-gcc2.95.3-136.tar.gz -C tools/compilers/ee-gcc2.95.3-136
    rm -f tools/ee-gcc2.95.3-136.tar.gz
    echo "ok: tools/compilers/ee-gcc2.95.3-136"
  fi
}

install_sony_compiler() {
  # Sony's ee-gcc 2.9-ee-991111 (Win32, run under wibo), which builds the SDK range (config/us/sony_gcc29.txt, docs/build/compiler-identification.md).
  # decomp.me calls the build 2.9-991111b; the release asset is the .tar.gz (the .tar.xz beside it is the Linux build). Required.
  local sha256=9ebbb042eb1e5d33d772293c5e9286a54dbec29865a3d7fbb398c97436f33583 directory=tools/compilers/ee-gcc2.9-991111b
  [[ -f $directory/bin/ee-gcc.exe ]] && return
  mkdir -p "$directory"
  curl -fsSL -o tools/ee-gcc2.9-991111b.tar.gz "https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111.tar.gz"
  echo "$sha256  tools/ee-gcc2.9-991111b.tar.gz" | shasum -a 256 -c - || { rm -f tools/ee-gcc2.9-991111b.tar.gz; exit 1; }
  tar -xzf tools/ee-gcc2.9-991111b.tar.gz -C "$directory"
  rm -f tools/ee-gcc2.9-991111b.tar.gz
  echo "ok: $directory"
}

install_libm_compiler() {
  # Sony's ee-gcc 2.9-ee-991111-01, which builds the libm functions that divide (config/us/sony_gcc29_01.txt): retail has nop; nop before every div.s there
  # and only this build writes them (docs/build/compiler-identification.md). A Linux i386 program: x86 Linux runs it, a Mac needs Docker running
  # (scripts/build/compile_unit.py linux_runner). Optional: without it those functions come from assembly and the image still matches.
  local sha256=ed684fd98f89d36b0121caab311052089103e3b36241fcef4338cc9ea41c75b8 directory=tools/compilers/ee-gcc2.9-991111-01
  [[ -f $directory/bin/ee-gcc ]] && return
  mkdir -p "$directory"
  if ! curl -fsSL -o tools/ee-gcc2.9-991111-01.tar.xz "https://github.com/decompme/compilers/releases/download/compilers/ee-gcc2.9-991111-01.tar.xz"; then
    echo "warning: could not download ee-gcc2.9-991111-01; the libm functions that divide will come from assembly" >&2
    rm -f tools/ee-gcc2.9-991111-01.tar.xz; return 0
  fi
  echo "$sha256  tools/ee-gcc2.9-991111-01.tar.xz" | shasum -a 256 -c - || { rm -f tools/ee-gcc2.9-991111-01.tar.xz; exit 1; }
  tar -xJf tools/ee-gcc2.9-991111-01.tar.xz -C "$directory"
  rm -f tools/ee-gcc2.9-991111-01.tar.xz
  echo "ok: $directory (Linux i386: needs Docker on a Mac, see compile_unit.py)"
  if [[ "$(uname -s)-$(uname -m)" != Linux-x86_64 ]] && ! command -v docker >/dev/null && [[ ! -x /Applications/Docker.app/Contents/Resources/bin/docker ]]; then
    echo "note: no Docker found; those functions will come from assembly until it runs" >&2
  fi
}

install_assembler() {
  # SN Systems' own assembler (ps2eeas 1.9.25.758), the one SN's ProDG driver runs. It puts the hazard nop after mtc1 only where the next
  # instruction reads the register, and pads short loops, as Sly 2's retail does. Retail pads them one nop less than this build does, so the
  # build uses a copy with one byte changed (tools/ps2eeas/Ps2EeAs-loop5.exe, made here from the pinned download, never committed;
  # scripts/build/compile_unit.py, docs/build/assembler.md "Short loops"). Pinned commit of a public mirror of the SN ProDG 3.01 tools.
  mkdir -p tools/ps2eeas
  if [[ ! -f tools/ps2eeas/Ps2EeAs.exe ]]; then
    curl -fsSL -o tools/ps2eeas/Ps2EeAs.exe "https://raw.githubusercontent.com/AngheloAlf/SN-Systems-ProDG_for_PS2_3.01/d74f6fe08d24e7cf0df48cb570d85ad04db167c5/usr/local/sce/ee/gcc/ee/bin/Ps2EeAs.exe"
    echo "cb5adda955e64626564212ef7e0c1434708c4e1ef423344a92ec8033306ed3aa  tools/ps2eeas/Ps2EeAs.exe" | shasum -a 256 -c - || { rm -f tools/ps2eeas/Ps2EeAs.exe; exit 1; }
  fi
  python3 scripts/build/compile_unit.py --make-assembler
  echo "ok: tools/ps2eeas/Ps2EeAs.exe, tools/ps2eeas/Ps2EeAs-loop5.exe"
}

install_native_assembler() {
  # Optional: a native build of ps2eeas, an MIT-licensed C99 reimplementation of the same assembler (pinned commit, built here from source, never
  # committed). scripts/build/compile_unit.py uses it when present; it gives objects identical to Ps2EeAs-loop5.exe (docs/build/assembler.md,
  # "The native build"), runs without wibo and is about six times faster. Without git or a C compiler the Windows assembler stays in use.
  local pin=95ac95d27cb78a3028a69aba7a57d8edc4bf3fe4 scratch
  [[ -x tools/ps2eeas/ps2eeas ]] && return
  if ! command -v git >/dev/null || ! command -v cc >/dev/null; then
    echo "note: no git or C compiler: the native assembler is not built, the Windows one is used"
    return 0
  fi
  scratch=$(mktemp -d)
  if git clone -q https://github.com/Joseph-DiGiovanni/ps2eeas.git "$scratch/ps2eeas" && git -C "$scratch/ps2eeas" checkout -q "$pin" \
     && make -s -C "$scratch/ps2eeas" >/dev/null; then
    mkdir -p tools/ps2eeas
    cp "$scratch/ps2eeas/ps2eeas" tools/ps2eeas/ps2eeas
    echo "ok: tools/ps2eeas/ps2eeas"
  else
    echo "note: the native assembler did not build: the Windows one is used"
  fi
  rm -rf "$scratch"
}

install_objdiff() {
  local asset sha256
  case "$(uname -s)-$(uname -m)" in
    Linux-x86_64) asset=objdiff-cli-linux-x86_64
                  sha256=e823ae932a56c68dcd86b68d12f2268c953e0c027402162c8a6dfa6a00d65008 ;;
    Darwin-arm64) asset=objdiff-cli-macos-arm64
                  sha256=27dbd79196394c246dde77ef0a6ac855ff6c568069171dd7db0093f39c03ee8d ;;
    *) echo "no prebuilt objdiff-cli for $(uname -sm)" >&2; return 0 ;;
  esac
  [[ -x tools/objdiff/objdiff-cli ]] && return
  mkdir -p tools/objdiff
  curl -fsSL -o tools/objdiff/objdiff-cli "https://github.com/encounter/objdiff/releases/download/v3.8.3/$asset"
  echo "$sha256  tools/objdiff/objdiff-cli" | shasum -a 256 -c - || { rm -f tools/objdiff/objdiff-cli; exit 1; }
  chmod +x tools/objdiff/objdiff-cli
  echo "ok: tools/objdiff/objdiff-cli"
}

if [[ ! -x .venv/bin/python ]]; then
  python3 -m venv .venv
  .venv/bin/pip install -q -r requirements.txt -r requirements-dev.txt
  echo "ok: .venv"
fi
install_binutils
install_compiler
install_sony_compiler
install_libm_compiler
install_assembler
install_native_assembler
install_objdiff

missing=0
for tool in python3 clang java analyzeHeadless; do
  command -v "$tool" >/dev/null || { echo "missing tool: $tool"; missing=1; }
done
exit $missing

#!/bin/sh
# SPDX-License-Identifier: GPL-3.0-or-later
# build_recon_compilers.sh [sn136|sony-b|sony-01 ...]: builds the source reconstructions of the compilers into work/ref/out/<name>/ with Docker
# (an i386 Debian container, the host the sources need; macOS has no 32-bit host). Local tools, never committed (work/ is ignored):
# docs/build/recon-compiler.md has the pins, the validation numbers and how compile_unit.py uses them (EE_SN_RECON).
#   sn136    SN 2.95.3 BUILD 1.36 cc1, cc1plus, cpp  (Joseph-DiGiovanni/gcc-2.95.3-sn, branch sn-ps2-1.36)       -> out/sn136
#   sony-b   Sony 2.9-ee-991111b cc1, cc1plus, cpp, as-new  (Joseph-DiGiovanni/ee-gcc-2.9-sony, ee-991111b)      -> out/sony991111b
#   sony-01  Sony 2.9-ee-991111-01 cc1, cc1plus, cpp, as-new  (same repository, branch ee-991111-01)             -> out/sony991111-01
set -eu

repository_root=$(cd "$(dirname "$0")/../.." && pwd)
reference_directory="$repository_root/work/ref"
docker_binary=${DOCKER:-/Applications/Docker.app/Contents/Resources/bin/docker}
export DOCKER_HOST="${DOCKER_HOST:-unix://$HOME/.docker/run/docker.sock}"
image=rb-ee-build

sn_url=https://github.com/Joseph-DiGiovanni/gcc-2.95.3-sn.git
sony_url=https://github.com/Joseph-DiGiovanni/ee-gcc-2.9-sony.git
sn_commit=d01b4cc07bf64716a60c4cbc7a57cb1175af323b       # sn-ps2-1.36
sony_b_commit=0733917299a231511229af2f10b2a13ec3c320e4   # ee-991111b
sony_01_commit=375b36f2d3a2ce8f59262e4f6c8e6aa89b176c91  # ee-991111-01

fetch() { # directory url commit
    if [ ! -d "$reference_directory/$1/.git" ]; then
        git clone --quiet "$2" "$reference_directory/$1" || true  # the -01 tree has paths that differ only in case: macOS warns, nothing used is affected
    fi
    git -C "$reference_directory/$1" checkout --quiet "$3"
}

mkdir -p "$reference_directory/out"
"$docker_binary" image inspect "$image" >/dev/null 2>&1 || {
    scratch=$(mktemp -d)
    printf 'FROM i386/debian:bookworm-slim\nRUN apt-get update && apt-get install -y --no-install-recommends gcc libc6-dev make flex bison m4 perl texinfo git ca-certificates && rm -rf /var/lib/apt/lists/*\n' >"$scratch/Dockerfile"
    "$docker_binary" build --platform linux/386 -t "$image" "$scratch"
    rm -rf "$scratch"
}

cflags='-O2 -std=gnu89 -fcommon -fwrapv -fno-strict-aliasing -w'

build_sn136() {
    fetch gcc-2.95.3-sn-136 "$sn_url" "$sn_commit"
    "$docker_binary" run --rm --platform linux/386 -v "$reference_directory/gcc-2.95.3-sn-136:/src:ro" -v "$reference_directory/out:/out" "$image" sh -c "
        set -e; rm -rf /build /srctree; mkdir /build; cp -r /src /srctree; cd /srctree; contrib/egcs_update --touch >/dev/null 2>&1 || true; cd /build
        CC='gcc -m32' CFLAGS='$cflags' /srctree/configure --host=i686-pc-linux-gnu --target=ee --enable-languages=c,c++ >configure.log 2>&1 || { tail -20 configure.log; exit 1; }
        make all-libiberty >libiberty.log 2>&1
        make -C gcc CFLAGS='$cflags' cc1 cc1plus cpp >gcc.log 2>&1 || { tail -30 gcc.log; exit 1; }
        mkdir -p /out/sn136; cp gcc/cc1 gcc/cc1plus gcc/cpp /out/sn136/"
}

build_sony() { # name directory commit extra-removal
    fetch "$2" "$sony_url" "$3"
    # Sony's parsers need bison 1.25, which the 2.9-ee-991111-01 tree carries: built first, used for both
    fetch ee-gcc-2.9-sony-01 "$sony_url" "$sony_01_commit"
    git -C "$reference_directory/ee-gcc-2.9-sony-01" checkout --quiet "$sony_01_commit"
    "$docker_binary" run --rm --platform linux/386 -v "$reference_directory/$2:/src:ro" -v "$reference_directory/ee-gcc-2.9-sony-01:/src01:ro" -v "$reference_directory/out:/out" "$image" sh -c "
        set -e
        cp -r /src01/bison /bisonbuild; cd /bisonbuild
        CC='gcc -m32' CFLAGS='$cflags' ./configure --prefix=/opt/bison125 >/dev/null 2>&1
        make CC='gcc -m32' CFLAGS='$cflags' >bison.log 2>&1; make install >>bison.log 2>&1
        export PATH=/opt/bison125/bin:\$PATH BISON_SIMPLE=/opt/bison125/share/bison.simple
        rm -rf /build /srctree; mkdir /build; cp -r /src /srctree
        cd /srctree; rm -rf $4; cd /build
        CC='gcc -m32' CFLAGS='$cflags' /srctree/configure --host=i686-pc-linux-gnu --target=ee --enable-c-cpplib --disable-nls >configure.log 2>&1 || { tail -20 configure.log; exit 1; }
        make CC='gcc -m32' CFLAGS='$cflags' all-gas >gas.log 2>&1 || { tail -20 gas.log; exit 1; }
        make -C libiberty CC='gcc -m32' CFLAGS='$cflags' >libiberty.log 2>&1
        make -C gcc CC='gcc -m32' CFLAGS='$cflags' cpp cc1 cc1plus >gcc.log 2>&1 || { tail -30 gcc.log; exit 1; }
        mkdir -p /out/$1; cp gcc/cc1 gcc/cc1plus gcc/cpp gas/as-new /out/$1/"
}

[ $# -gt 0 ] || set -- sn136 sony-b sony-01
for target in "$@"; do
    case $target in
        sn136) build_sn136 ;;
        sony-b) build_sony sony991111b ee-gcc-2.9-sony-b "$sony_b_commit" ' ' ;;
        sony-01) build_sony sony991111-01 ee-gcc-2.9-sony-01 "$sony_01_commit" 'tcl tk itcl tix expect dejagnu gdb libgui newlib libgloss libstdc++ libio mmalloc readline gprof make diff gperf byacc send-pr winsup intl patch utils texinfo examples etc dosrel bsp libtermcap xiberty' ;;
        *) echo "unknown target: $target (sn136, sony-b, sony-01)" >&2; exit 2 ;;
    esac
    echo "built $target into $reference_directory/out"
done

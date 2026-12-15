# Shared build environment for the Rule of Rose decomp.
#
# The PS2 compilers are 32-bit Linux (SCE builds) or Windows (SN Systems
# builds, run through wibo) binaries, so the image is linux/amd64; on Apple
# Silicon Docker runs it under Rosetta.
#
#   docker build --platform linux/amd64 -t ror-build docker/
#   docker run --rm -v "$PWD":/work -w /work ror-build <command>
#
# All EE-GCC 2.9x candidates are installed under /compilers/ps2/<id> (same
# ids and tarballs as decomp.me). Once the game's compiler is identified the
# others can be dropped to slim the image.
FROM --platform=linux/amd64 debian:bookworm-slim

RUN dpkg --add-architecture i386 \
 && apt-get update \
 && apt-get install -y --no-install-recommends \
      ca-certificates curl xz-utils python3 python3-venv libc6:i386 \
      binutils-mips-linux-gnu make ninja-build git \
      gdb \
 && rm -rf /var/lib/apt/lists/*

# Python tooling for splitting and building, every version pinned
# (requirements.txt at the repo root pins the host's tools/.venv the same).
RUN python3 -m venv /opt/venv \
 && /opt/venv/bin/pip install --no-cache-dir \
      "splat64[mips]==0.50.0" spimdisasm==1.42.4 rabbitizer==1.16.2 \
      pyelftools==0.33 ninja_syntax==1.7.2 intervaltree==3.1.0 \
      PyYAML==6.0.3 pylibyaml==0.1.0 tqdm==4.67.1 colorama==0.4.6
ENV PATH="/opt/venv/bin:$PATH"

# Every download is checked against docker/SHA256SUMS: release assets can be
# replaced, and this project depends on exact bytes (2026-12-11 review).
# fetch <url> <file>: download to /tmp/dl/<file> and verify it.
COPY SHA256SUMS /tmp/SHA256SUMS
RUN printf '%s\n' '#!/bin/sh' 'set -e' 'mkdir -p /tmp/dl' \
      'curl -fsSL -o "/tmp/dl/$2" "$1"' \
      'cd /tmp/dl && grep "  $2\$" /tmp/SHA256SUMS | sha256sum -c --quiet -' \
      > /usr/local/bin/fetch && chmod +x /usr/local/bin/fetch

ARG WIBO_VERSION=1.2.0
RUN fetch "https://github.com/decompals/wibo/releases/download/${WIBO_VERSION}/wibo-i686" wibo-i686 \
 && mv /tmp/dl/wibo-i686 /usr/local/bin/wibo && chmod +x /usr/local/bin/wibo

ARG DL=https://github.com/decompme/compilers/releases/download/compilers
WORKDIR /tmp/dl

# SCE toolchain builds (Linux binaries)
RUN set -e; for id in ee-gcc2.9-990721 ee-gcc2.9-991111 ee-gcc2.9-991111a \
                     ee-gcc2.9-991111-01 ee-gcc2.96; do \
      mkdir -p /compilers/ps2/$id; \
      fetch "$DL/$id.tar.xz" $id.tar.xz; tar xJf /tmp/dl/$id.tar.xz -C /compilers/ps2/$id; \
    done
RUN mkdir -p /compilers/ps2/ee-gcc2.9-991111-01-dtls13010 \
 && fetch "$DL/ee-gcc2.9-991111-01-dtls13010.tar.gz?2025-04-10" ee-gcc2.9-991111-01-dtls13010.tar.gz \
 && tar xzf /tmp/dl/ee-gcc2.9-991111-01-dtls13010.tar.gz -C /compilers/ps2/ee-gcc2.9-991111-01-dtls13010

# SN Systems ProDG builds (Windows binaries, run with wibo)
RUN set -e; for id in ee-gcc2.95.2-273a ee-gcc2.95.3-114 ee-gcc2.95.3-136; do \
      mkdir -p /compilers/ps2/$id; \
      fetch "$DL/$id.tar.gz" $id.tar.gz; tar xzf /tmp/dl/$id.tar.gz -C /compilers/ps2/$id; \
    done
RUN fetch "$DL/ps2_compilers.tar.xz" ps2_compilers.tar.xz && tar xJf /tmp/dl/ps2_compilers.tar.xz \
 && for id in ee-gcc2.95.2-274 ee-gcc2.95.3-107; do \
      mkdir -p /compilers/ps2/$id && cp -r $id/* /compilers/ps2/$id/; \
    done \
 && rm -rf /tmp/dl/*

# EE-GCC 3.2 (SCE, 2003-2004): SCE Japan's i3d library (mw/i3d,
# 0x218500..0x237D00) is built with it at -O2 (it uses $t7/$t6 first and
# 8-aligns every function, which no 2.9x build does; checked 2026-11-30).
RUN set -e; mkdir -p /compilers/ps2/ee-gcc3.2-040921 \
 && fetch "$DL/ee-gcc3.2-040921.tar.xz" ee-gcc3.2-040921.tar.xz \
 && tar xJf /tmp/dl/ee-gcc3.2-040921.tar.xz -C /compilers/ps2/ee-gcc3.2-040921 \
 && mkdir -p /compilers/ps2/ee-gcc3.2-030926 \
 && fetch "$DL/ee-gcc3.2-030926.tar.gz" ee-gcc3.2-030926.tar.gz \
 && tar xzf /tmp/dl/ee-gcc3.2-030926.tar.gz -C /compilers/ps2/ee-gcc3.2-030926 \
 && rm -rf /tmp/dl/*

# objdiff-cli (encounter/objdiff, Apache-2.0): per-function progress report
# for decomp.dev (tools/objdiff_report.sh; objdiff.json from configure.py).
RUN fetch https://github.com/encounter/objdiff/releases/download/v3.8.3/objdiff-cli-linux-x86_64 objdiff-cli-linux-x86_64 \
 && mv /tmp/dl/objdiff-cli-linux-x86_64 /usr/local/bin/objdiff-cli && chmod +x /usr/local/bin/objdiff-cli

# ee-gcc 2.96 reads 8 bytes of a 4-byte pointer field when it checks a
# reg+symbol address, so its output followed stale heap words (the host's
# addresses, and every identifier a header adds). Patch it to decide as on
# SCE's hosts; keep the stock binary as ee-gcc2.96-stock and diagnostic
# builds (docs/EE_GCC_TECHNIQUES.md, "Host heap addresses").
COPY eegcc296_heapfix.py /tmp/eegcc296_heapfix.py
RUN python3 /tmp/eegcc296_heapfix.py /compilers/ps2 && rm /tmp/eegcc296_heapfix.py

RUN chmod -R a+rX /compilers && find /compilers -type f \( -path "*/bin/*" -o -name "*.exe" -o -path "*/gcc-lib/*" \) -exec chmod +x {} +

COPY ee-cc /usr/local/bin/ee-cc
RUN chmod +x /usr/local/bin/ee-cc

WORKDIR /work

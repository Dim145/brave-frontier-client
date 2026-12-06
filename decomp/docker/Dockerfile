# Decompilation image (batch C5): the exact compiler of libgame.so and the comparison tools.
# libgame.so carries "Android (7019983 based on r365631c3) clang version 9.0.9": the one of NDK r21e.
# NDK r21e exists only for linux-x86_64: image in linux/amd64 (Rosetta on Apple Silicon Mac).
FROM --platform=linux/amd64 debian:bookworm-slim

ARG DEBIAN_FRONTEND=noninteractive
RUN apt-get update \
 && apt-get install -y --no-install-recommends ca-certificates curl unzip python3 python3-venv make \
 && rm -rf /var/lib/apt/lists/*

# NDK r21e (21.4.7075529), SHA-1 sum published by Google. We keep the LLVM toolchain, its sysroot and the
# libc++ headers from sources/cxx-stl, those of ndk-build (with the "extern template" of std::string).
ARG NDK_ZIP=android-ndk-r21e-linux-x86_64.zip
ARG NDK_SHA1=c3ebc83c96a4d7f539bd72c241b2be9dcd29bda9
RUN curl -fsSLo /tmp/ndk.zip "https://dl.google.com/android/repository/${NDK_ZIP}" \
 && echo "${NDK_SHA1}  /tmp/ndk.zip" | sha1sum -c - \
 && unzip -q /tmp/ndk.zip 'android-ndk-r21e/toolchains/llvm/*' 'android-ndk-r21e/source.properties' \
      'android-ndk-r21e/sources/cxx-stl/llvm-libc++/include/*' 'android-ndk-r21e/sources/cxx-stl/llvm-libc++abi/include/*' \
      'android-ndk-r21e/sources/cxx-stl/llvm-libc++/libs/arm64-v8a/*' -d /opt \
 && rm /tmp/ndk.zip \
 && mv /opt/android-ndk-r21e /opt/ndk
ENV NDK=/opt/ndk
ENV PATH=/opt/ndk/toolchains/llvm/prebuilt/linux-x86_64/bin:$PATH

RUN python3 -m venv /opt/venv \
 && /opt/venv/bin/pip install --no-cache-dir "pyelftools==0.31" "capstone==5.0.3"
ENV PATH=/opt/venv/bin:$PATH

WORKDIR /decomp

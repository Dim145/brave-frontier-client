# Ghidra in headless mode (batch C5): analyses libgame.so once, then exports the C pseudo-code
# of the requested functions. Ghidra 12.2 ships its native decompiler only for linux_x86_64: image
# in linux/amd64 (Rosetta on Apple Silicon Mac).
FROM --platform=linux/amd64 eclipse-temurin:25-jdk-noble

ARG DEBIAN_FRONTEND=noninteractive
RUN apt-get update \
 && apt-get install -y --no-install-recommends ca-certificates curl unzip \
 && rm -rf /var/lib/apt/lists/*

# Ghidra 12.2 (2026-10-22), SHA-256 sum published with the release.
ARG GHIDRA_URL=https://github.com/NationalSecurityAgency/ghidra/releases/download/Ghidra_12.2_build/ghidra_12.2_PUBLIC_20261016.zip
ARG GHIDRA_SHA256=2c2cd776db3c1f6a097ba418922378ac3649cadd5e844a6f5f088ae628a7be67
RUN curl -fsSLo /tmp/ghidra.zip "$GHIDRA_URL" \
 && echo "$GHIDRA_SHA256  /tmp/ghidra.zip" | sha256sum -c - \
 && unzip -q /tmp/ghidra.zip -d /opt \
 && rm /tmp/ghidra.zip \
 && mv /opt/ghidra_12.2_PUBLIC /opt/ghidra \
 && rm -rf /opt/ghidra/docs /opt/ghidra/Extensions/Eclipse \
 && sed -i 's/^MAXMEM=.*/MAXMEM=${MAXMEM:-6G}/' /opt/ghidra/support/analyzeHeadless \
 && grep -n '^MAXMEM' /opt/ghidra/support/analyzeHeadless \
 && ls /opt/ghidra/Ghidra/Features/Decompiler/os/
ENV GHIDRA=/opt/ghidra
WORKDIR /decomp

# Client build image: JDK, Android SDK and Gradle. Nothing is installed on the host.
#   docker build --platform linux/amd64 -t bf-client:build docker
# linux/amd64 even on an Apple Silicon Mac: aapt2 and the Linux build-tools only exist for x86_64.
#
# Building this image accepts the Android SDK license (sdkmanager --licenses):
# whoever builds it accepts its terms.
FROM eclipse-temurin:17-jdk-noble

ARG CMDLINE_TOOLS=11076708
ARG CMDLINE_TOOLS_SHA256=2d2d50857e4eb553af5a6dc3ad507a17adf43d115264b1afc116f95c92e5e258
ARG GRADLE_VERSION=8.11.1
ARG GRADLE_SHA256=f397b287023acdba1e9f6fc5ea72d22dd63669d59ed4a289a29b1a76eee151c6
ARG ANDROID_PLATFORM=android-35
ARG BUILD_TOOLS=35.0.0
# NDK and CMake: the mod loader (app/src/main/cpp).
ARG NDK=27.2.12479018
ARG CMAKE=3.22.1

ENV ANDROID_HOME=/opt/android-sdk \
    GRADLE_HOME=/opt/gradle \
    GRADLE_USER_HOME=/cache/gradle

RUN apt-get update \
 && apt-get install -y --no-install-recommends curl unzip zip python3 \
 && rm -rf /var/lib/apt/lists/*

RUN curl -fsSLo /tmp/tools.zip "https://dl.google.com/android/repository/commandlinetools-linux-${CMDLINE_TOOLS}_latest.zip" \
 && echo "${CMDLINE_TOOLS_SHA256}  /tmp/tools.zip" | sha256sum -c - \
 && mkdir -p "$ANDROID_HOME/cmdline-tools" \
 && unzip -q /tmp/tools.zip -d "$ANDROID_HOME/cmdline-tools" \
 && mv "$ANDROID_HOME/cmdline-tools/cmdline-tools" "$ANDROID_HOME/cmdline-tools/latest" \
 && rm /tmp/tools.zip

RUN yes | "$ANDROID_HOME/cmdline-tools/latest/bin/sdkmanager" --licenses > /dev/null \
 && "$ANDROID_HOME/cmdline-tools/latest/bin/sdkmanager" --install \
        "platforms;${ANDROID_PLATFORM}" "build-tools;${BUILD_TOOLS}" "platform-tools" \
        "ndk;${NDK}" "cmake;${CMAKE}" > /dev/null

RUN curl -fsSLo /tmp/gradle.zip "https://services.gradle.org/distributions/gradle-${GRADLE_VERSION}-bin.zip" \
 && echo "${GRADLE_SHA256}  /tmp/gradle.zip" | sha256sum -c - \
 && unzip -q /tmp/gradle.zip -d /opt \
 && mv "/opt/gradle-${GRADLE_VERSION}" "$GRADLE_HOME" \
 && rm /tmp/gradle.zip

ENV PATH="$GRADLE_HOME/bin:$ANDROID_HOME/build-tools/${BUILD_TOOLS}:$PATH"

WORKDIR /client

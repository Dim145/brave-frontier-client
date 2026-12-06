plugins {
    id("com.android.application")
}

// What scripts/build.sh takes from the original APK (never versioned):
// assets/, jniLibs/arm64-v8a/ (libgame.so, libc++_shared.so), res/ (icons, opening video).
val extracted: String? = providers.gradleProperty("bf.extracted").orNull
val appPackage: String = providers.gradleProperty("bf.package").getOrElse("sg.gumi.bravefrontdev")
val appName: String = providers.gradleProperty("bf.name").getOrElse("BF Dev (local)")

android {
    // The Java classes keep their original names: the native code looks them up by these names.
    namespace = "sg.gumi.bravefrontier"
    compileSdk = 35
    // The ones of the image (docker/Dockerfile), rather than the plugin's default value.
    buildToolsVersion = "35.0.0"

    defaultConfig {
        applicationId = appPackage
        minSdk = 21
        targetSdk = 35
        versionCode = 11014182
        versionName = "2.19.6.0"
        resValue("string", "app_name", appName)
        ndk {
            abiFilters += "arm64-v8a"
        }
        externalNativeBuild {
            cmake {
                arguments += "-DANDROID_STL=none"
            }
        }
    }

    // The mod loader (libbfmod.so), compiled here; the one of the image (docker/Dockerfile).
    ndkVersion = "27.2.12479018"
    externalNativeBuild {
        cmake {
            path = file("src/main/cpp/CMakeLists.txt")
            version = "3.22.1"
        }
    }

    buildTypes {
        release {
            isMinifyEnabled = false
        }
    }

    buildFeatures {
        buildConfig = true
        resValues = true
        prefab = true
    }

    compileOptions {
        sourceCompatibility = JavaVersion.VERSION_1_8
        targetCompatibility = JavaVersion.VERSION_1_8
    }

    sourceSets["main"].apply {
        if (extracted != null) {
            assets.srcDir("$extracted/assets")
            jniLibs.srcDir("$extracted/jniLibs")
            res.srcDir("$extracted/res")
        }
    }

    packaging {
        jniLibs {
            // Like the original: compressed libraries, extracted at install time.
            useLegacyPackaging = true
            // The game libraries stay byte for byte the ones realigned by
            // tools/align_16k.py: the plugin must not rewrite them by "stripping" them.
            keepDebugSymbols += listOf("**/libgame.so", "**/libc++_shared.so")
        }
    }

    androidResources {
        // The engine opens music and videos through AssetManager.openFd: uncompressed.
        noCompress += listOf("mp3", "mp4", "ogg", "wav", "png", "jpg")
    }

    lint {
        checkReleaseBuilds = false
        abortOnError = false
    }
}

dependencies {
    implementation("androidx.core:core:1.13.1")
    // Downloads of the game files (sg.gumi.util.HttpConnectionMgr, AsyncFileLoad).
    // httpclientandroidlib 1.1.2 (Apache 2.0) is not on Maven Central: jar taken from decompfrontier,
    // same 574 classes as the original (SHA-256 0ea2339f…aa837).
    implementation(files("libs/httpclientandroidlib-1.1.2.jar"))
    // Guild raids (sg.gumi.bravefrontier.BraveFrontierPusher).
    // 2.x: Java-WebSocket 1.5, which checks the wss host name (Android 7 and later).
    implementation("com.pusher:pusher-java-client:2.4.4")
    // The version pusher-java-client 2.4.4 depends on, named here because com.pusher.client.PrivateCaPusher
    // calls WebSocketClient.setSocketFactory (it only reaches the runtime classpath otherwise).
    implementation("org.java-websocket:Java-WebSocket:1.5.3")
    // Native function hooking for the mod loader (MIT).
    implementation("com.bytedance.android:shadowhook:1.1.1")
    // Push notifications through UnifiedPush (bfclient.push; Apache 2.0). It pulls in kotlin-stdlib and Tink.
    implementation("org.unifiedpush.android:connector:3.3.6")
}

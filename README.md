# Brave Frontier client for private servers

Rebuild of the Android client of Brave Frontier Global 2.19.6.0, to play on a private server.

- **The Java code is rebuilt** from the sources of this repository: the game's Android layer,
  decompiled by [decompfrontier](https://github.com/decompfrontier/client), without the original's
  advertising, analytics and billing SDKs.
- **The native code stays the game's own**: `libgame.so`, the engine and all the logic, is taken as
  is from the APK you provide, along with the game files and the icons. This repository contains no
  game data (see [NOTICE](NOTICE)).

Non-commercial project, neither affiliated with nor endorsed by Alim or gumi.

## Building

You need Docker, and an APK of Brave Frontier Global 2.19.6.0 (original, or already patched for your
server). Nothing is installed on the machine: the JDK, the Android SDK and Gradle are in the
`bf-client:build` image (`docker/Dockerfile`), built on the first call.

```bash
scripts/build.sh <source APK> <output APK> [keystore.properties] [package] [display name]
```

- **Building the image accepts the Android SDK license** (`sdkmanager --licenses`).
- The image is `linux/amd64`: aapt2 and the Linux build-tools only exist for x86_64. On an Apple
  Silicon Mac, Docker Desktop runs it through Rosetta.
- `keystore.properties`: keys `storeFile`, `alias`, `password`; the keystore is looked up next to
  the file. Without it, the APK is not signed.
- Default package: `sg.gumi.bravefrontdev`; display name: "BF Dev (local)".

### Checking the JNI contract

The native code calls Java methods by name. A missing method does not show at compile time, only as
a crash in the game. `tools/jni_contract.py` compares the original APK and the built APK, and lists
each method expected by the native code that is missing or has changed:

```bash
scripts/contract.sh <original APK> <built APK>
```

As of 2026-11-15: 358 required methods, 0 deviations.

### Unit tests

The plain Java classes (renaming of what an older build stored, push messages of both contracts,
ids of disabled mods) have JVM tests in `app/src/jvmTest`, run in the same image:

```bash
scripts/jvm-test.sh
```

## Choosing your server

On first launch, the client asks for the server address, in a screen styled like the game: download
background, golden window, the game's buttons and font, read at run time from the APK's assets
(`app/src/main/java/bfclient/server/GameStyle.java`); without these files, the screen keeps a plain
Android style. It asks for the address (`bf.example.org`, `192.168.0.10:9960` or an
`http://…`/`https://…` URL). You can test it before playing. Afterwards, the game starts directly; a
long press on the icon offers "Change server".

- **Changing server (another host) erases the game data on the device.** The account stays on the
  previous server: you get it back with your username and password (Menu › Account).
  - The same host with another port or another scheme (HTTPS behind a proxy) stays the same server:
    nothing is erased.
  - The erasing runs on a separate thread. If the game is already running, it waits for the next
    startup, before `libgame.so` is loaded, so that the game rewrites nothing in the meantime.
  - An entered CA must be a readable PEM certificate (never a private key). The "Test" check uses
    it.
- **HTTPS**: the client trusts the system's certificate authorities (Let's Encrypt…), the CA pinned
  in the binary, and an optional CA given in the advanced options (server with its own CA).
- **Game files** (`/content`, `/mst`): over HTTPS for an HTTPS server with a public certificate
  (Let's Encrypt…), on the same address; a proxy that redirects port 80 to HTTPS no longer gets in
  the way (the original always fetched them over HTTP, without following redirects). Advanced
  options, "Files host":
  - empty: the server address over HTTPS (HTTPS server without its own CA); otherwise over HTTP,
    without its port if the API is over HTTPS, as before;
  - `host[:port]` or `http://host[:port]`: over HTTP (API over HTTPS, files on a separate HTTP
    port);
  - `https://host[:port]`: over HTTPS, rejected with an HTTP server or its own CA.
  The entered host is only used to re-download the tables when `/dls` does not announce its
  `resource` host; the scheme applies to all files.
  - **Limitation**: the MST tables (`/mst/…`) go through the game's Java (httpclientandroidlib),
    which only trusts the system's authorities, like pusher-java-client. With its own CA, they
    would fail over HTTPS: the files therefore stay over HTTP there.
- **How**: the mod loader `libbfmod.so` (`app/src/main/cpp`, ShadowHook) adjusts `libgame.so` at
  load time. It intercepts `SERVICE_PHP_URL()` and curl's TLS callback, reassigns the re-download
  host and sets the http/https scheme of the API and of the files. Files over HTTPS:
  `CommonUtils::getResourceUrl` takes the API's `https://` literal, and the curl handle of a
  download (`processFileTask`, which does not go through `configureCURL`) receives the API's TLS
  settings just before its `curl_easy_perform`. It first checks that `libgame.so` is indeed the
  expected binary (Build ID), then each patch site. The client therefore builds just as well from
  the original APK as from an already patched APK.

## Private server features

The mod adjusts `libgame.so` at load time, in C (`app/src/main/cpp/accounts.c`, `language.c`,
`time.c`, `connection.c`, `session.c`, `reload.c`, `shop.c`, `multisummon.c`, `newspage.c`, `plate.c`, `push.c`): it
intercepts game functions by name, by address (libcurl, linked without symbols) or from a specific
call site, and rewrites a few entries of method tables. It writes no byte of code into the game,
except for the http/https scheme (API and files).

- **accounts**: Account button in the menu, username and password entry from the title screen,
  "Secure your account?" reminder;
- **language**: phone language by default, language choice in the settings, French column;
- **shop**: the Gems button opens the server's shop page. It asks the server for the page with the
  password `#shop` when the server announced contract 2 or later in `/bf/push/config`, `#boutique`
  otherwise (every server with a shop accepts `#boutique`; a server of contract 2 accepts both). The
  client reads `/bf/push/config` only while push notifications are on: with them off, or before the
  server has answered once, the button sends `#boutique`. The contract seen last is kept in the
  `server_contract` preference and forgotten when the server changes.
- **multisummon** (`multisummon.c`): a "Multi Summon" button in the window of a gate paid in
  gems (the one between the gate and its summon), for 10 summons in one request at 10 times the
  gate's gem price; the single summon stays as it is. The game draws that button only for Honor
  gates, but its touch handler and its request already take a count and the gate's currency; the
  server takes up to 10 summons per request when its FeatureCheck says `"multisummon": 1` (the
  server's default).
  - The mod intercepts `SummonsDetailScene::setGachaInfo`. On a gem gate, it moves the x of the
    `summons_btn` layout for the time of the call, so the game draws its Summon button in the
    left quarter of the frame, as on an Honor gate. Then it adds the Honor gates' button
    (`gacha_multi_summons_btn1.png`, from the game files) in the right quarter, with tag 3, a red
    "10" badge, and the total price above it ("30 Gems").
  - The button is active from 10 summons' worth of gems, greyed out below. A tap summons at once,
    like the single summon of a gem gate: the window is the confirmation.
  - When the player has summon tickets, the game draws "Use Summon Tickets" right of its button:
    the Summon button then goes against the frame's left and the multi button, a little smaller,
    to the right of the box.
  - The multi summon is always paid in gems: with the box ticked, and on a gate that takes its own
    tickets (for example "Rare Summon: All Star" and its "Brave Summon Ticket": the window reads
    "Summon once for 1 Brave Summon Ticket"), where the single summon uses a ticket when the player
    has one.
  - Left alone: Honor gates (the game's own button), unit selector gates (the server does not sell
    them), resummon gates, the tutorial gate, and every gate when the server sends
    `"multisummon": 0` or forces summon tickets; the log says why (tag `bfmod`, "multisummon: no
    button"). Details at the top of `multisummon.c`.
- **newspage** (`newspage.c`): on a screen more than twice as tall as it is wide, the News page
  (and the other pages of `WebViewScene`) sits inside its popup. The game puts it at a fixed
  height meant for 2:1 screens; on a 904 × 2316 screen it came out about 240 px too high, over the
  popup's title. The mod puts it 44 units below the top of the game's 320 × 568 picture, centred
  on the screen, as a 16:9 screen has it.
- **plate** (`plate.c`): the time frame painted at the bottom right of a Vortex banner, empty in the
  original when the dungeon has no time limit, shows "∞" instead. The server marks these dungeons
  (period text `s2gM3deu` starting with "∞", E57 in the server's `docs/intended-deviations.md`); the
  mod writes that text where the game would write the time left, on dungeon banners and on the tile
  of an area with a single dungeon. With a server that sends nothing, the frame stays empty.
- **time** (`time.c`, `ServerTimeZone.java`): the server time is shown in the server's time zone
  (`getServerTimeZone.php`) instead of "PST" (E44 in the server's
  `docs/intended-deviations.md`).
- **wait** (`connection.c`): the network thread's loop sleeps 1 s when curl gives it no timeout,
  which happens after each TLS handshake. It now waits only 10 ms: an HTTPS request no longer loses
  a second.
- **connection** (`connection.c`): curl's connection cache is kept from one request to the next
  (keep-alive), with TCP keepalive. It is reused as long as it was last used less than the delay
  announced by the server (`X-BF-Keep-Alive` header of `getServerTimeZone.php`) minus 10 s ago, or
  50 s without an announcement. API requests no longer reopen TCP and TLS every time
  (E45 in the server's `docs/intended-deviations.md`).
- **session** (`session.c`): the TLS session of a connection is resumed by the next one to the same
  server (abbreviated handshake, one round trip fewer). TLS tickets, which curl disables, are
  turned back on: Go's TLS server only resumes a session by ticket. The session is kept in memory
  only.
- **reload** (`reload.c`): a file that the game deletes at login, on the order of a new row
  of the `F_RELOAD_FILE_MST` table (for example a seasonal theme of the server), is removed from
  `FileLoader`'s table of downloaded files. The game therefore downloads it again on this launch
  instead of the next one (X19 in the server's `docs/intended-deviations.md`).
- **push** (`push.c`, `bfclient/push`): the server's push notifications through UnifiedPush,
  without Google or Firebase (`docs/push-notifications.md` in the server).
  - At launch, the client reads the server's VAPID key and contract (`/bf/push/config`; 404:
    nothing is registered), then registers with the installed distributor (ntfy, from F-Droid).
  - Contract: the registration starts with `up2|` when the server announces `"contract": 2` or
    more, with `up1|` when it announces none (a server older than contract 2); the same prefix for
    an unregistration (`up2|-`, `up1|-`). Messages of both versions are understood (`"v":2` with
    the English category and tag words, `"v":1` with those of contract 1) and go to the same
    channels.
  - The mod intercepts `JsonNode::addParam(const char*, const char*)`; for the sole call from
    `InitializeRequest::createBody` (return at `0x13a52ec`), it adds to the login block the key
    `dzhBs92A` with the registration (push endpoint, keys, allowed categories). The server reads it
    under the player's session.
  - One Android channel per category (`bf_push_raid`, `bf_push_event`, `bf_push_gift`,
    `bf_push_friend`, `bf_push_server`: guild raids, new week, gifts, friends, server): turning one
    off tells the server at the next login.
  - "Notifications" shortcut (long press on the icon): status, choice of distributor, link to ntfy.
- **guild raids** (in Java, not in the mod): the Pusher WebSocket goes to the API host instead of
  `ws.pusherapp.com` (`BraveFrontierPusher.pointToApiHost`), and the device name ends with `_bfrt1`
  (`BraveFrontierJNI.getDeviceModel`), the signal that makes the server hand out the Pusher key
  (`docs/guild-raids.md` in the server). With an HTTPS server under the player's CA, the channel
  authentication (`PrivateCaAuthorizer`) and the `wss` WebSocket (`com.pusher.client.PrivateCaPusher`,
  which hands `pusher-java-client` 2.4.4 another socket factory) trust that CA as well as the
  system's authorities; the host name is still checked. Limitation: the `wss` WebSocket checks the
  host name from Android 7 on only; before Android 7, the client does not open it over TLS.

Each one is applied only if what it requires is in the APK, and can be turned off with the
`disabled_mods` preference of `BFCLIENT` (ids separated by commas: `accounts`, `language`, `time`,
`wait`, `connection`, `session`, `push`, `reload`, `shop`, `multisummon`, `newspage`, `plate`). From the original APK,
this game data is added at build time:

```bash
BF_ASSETS="<directory>" scripts/build.sh <original APK> <output APK> [keystore.properties]
```

The directory holds, flat, the 13 files of the transfer screens, `text_local.csv` with a French
column and the `fr_*.png` images. An APK already patched by the server's tool already contains them.

## Decompiled functions

The loader can also replace functions of `libgame.so` with their matching decompiled version
(`decomp/`). `decomp/scripts/library.sh` builds `libbfdecomp.so` with the functions of
`decomp/replacements/list.txt`, and the build adds it to the APK:

```bash
BF_NATIVE="<directory>/libbfdecomp.so" scripts/build.sh <source APK> <output APK> [keystore.properties]
```

At launch, `libbfdecomp.so` is loaded after `libgame.so`; `app/src/main/cpp/replacements.c` puts
each function of its table in place of the original (ShadowHook), and the Android log records the
first call of each (tag `bfdecomp`). Without `libbfdecomp.so`, nothing changes.

## Installing over an older build

An update keeps what the phone stored. The builds older than 2026-12-06 used French names; the
first start of a newer build renames them before anything reads them (`bfclient.update.Update`,
called first by the application, in its main process):

- the preferences of `BFCLIENT`: `serveur_adresse`, `serveur_https`, `serveur_ca`,
  `serveur_fichiers`, `effacement_en_attente`, `mods_desactives`, `push_adresse`,
  `push_deja_inscrit`, `push_etat`, `push_coupe`, `notifications_demandees` become
  `server_address`, `server_https`, `server_ca`, `server_files`, `erase_pending`, `disabled_mods`,
  `push_address`, `push_ever_registered`, `push_state`, `push_disabled`,
  `notifications_requested`, with the words of `push_state` and the mod ids of `disabled_mods`
  translated; one commit, done again at the next start if it was interrupted;
- the notification channels `bf_push_evenement`, `bf_push_cadeau`, `bf_push_ami`,
  `bf_push_serveur` become `bf_push_event`, `bf_push_gift`, `bf_push_friend`, `bf_push_server`,
  created with the settings Android lets an app read back (importance, a blocked channel staying
  blocked, sound, vibration, light, badge, a private or secret lock-screen visibility), then deleted;
- the launcher entry keeps its old name, `bfclient.serveur.ChoixServeurActivity`, as an alias of
  `bfclient.server.ServerChoiceActivity`: home-screen icons, pinned shortcuts, pending
  notifications and recent apps keep working; the pinned "Change server" shortcut of an older build
  (id `changer-serveur`, extra `bfclient.changer`) is updated in place.

## What changes compared to the original

- **SDKs removed**: Firebase (Crashlytics, messaging), Tapjoy, Facebook, AppsFlyer, IronSource,
  Vungle, Google Play services (Games, Analytics, ads), Google Play billing, AdWords.
  - The native code still calls Tapjoy, Soomla, Facebook and Google Play Games: their classes
    remain, doing nothing. Nobody is signed in, no ad is available, a Google Play purchase fails
    like a declined payment.
  - `com/tapjoy` is generated from the original's API by `tools/tapjoy_stubs.py`.
- **YouTube videos**: the game's WebView plays them, like the original's Amazon versions; the
  YouTube player for Android no longer works since 2023.
- **Manifest**: without the components and permissions of the removed SDKs;
  `usesCleartextTraffic` for the game's web pages served over HTTP.
- **Recent Android**: target version 35 (the original: 30).
  - Immutable `PendingIntent`s.
  - Notification permission requested once, on first launch (Android 13 and later).
  - Call listening only if READ_PHONE_STATE is granted.
- **16 KB pages**: `tools/align_16k.py` realigns `libgame.so` and `libc++_shared.so` without
  recompiling them.
  - It inserts padding into the file, raises `p_align` to 16 KB and brings the end of `GNU_RELRO`
    to a 16 KB boundary.
  - Tested on an Android 16 emulator with 16 KB pages. Without this realignment, Android 16 starts
    the game in compatibility mode, with a warning.
- **Decompilation errors fixed**: for example `BraveFrontier.onActivityResult`, which called itself
  instead of calling `super`.

## Layout

| Path | Contents |
|---|---|
| `app/src/main/java` | the game's Java layer (`sg/gumi`, `org/cocos2dx/lib`, `com/soomla`), empty Tapjoy classes, our code (`bfclient`: server choice, mod loader) |
| `app/src/main/cpp` | mod loader `libbfmod.so` (C, ShadowHook) |
| `app/src/main/res` | the client's own resources (strings, video layout, adaptive icon) |
| `app/src/jvmTest` | JVM tests of the plain Java classes (`scripts/jvm-test.sh`) |
| `app/libs` | `httpclientandroidlib-1.1.2.jar` (not found on Maven Central) |
| `docker/` | build image |
| `scripts/build.sh` | build in Docker |
| `scripts/contract.sh` | JNI contract check in Docker |
| `scripts/jvm-test.sh` | JVM tests in Docker |
| `tools/` | APK extraction and build (`build.py`), JNI contract, generation of the Tapjoy classes |
| `decomp/` | matching decompilation of `libgame.so`: original compiler, comparator, decompiled functions ([decomp/README.md](decomp/README.md)) |

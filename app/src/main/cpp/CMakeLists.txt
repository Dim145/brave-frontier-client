cmake_minimum_required(VERSION 3.22.1)
project(bfmod C)

# ShadowHook (MIT), fourni par l'AAR com.bytedance.android:shadowhook (prefab).
find_package(shadowhook REQUIRED CONFIG)

add_library(bfmod SHARED bfmod.c shop.c accounts.c connection.c time.c language.c multisummon.c newspage.c plate.c push.c reload.c replacements.c session.c)
target_compile_options(bfmod PRIVATE -Wall -Wextra -Werror -O2 -fvisibility=hidden)
target_link_libraries(bfmod shadowhook::shadowhook log dl)
# Pages de 16 Ko (Android 15 et suivants).
target_link_options(bfmod PRIVATE "-Wl,-z,max-page-size=16384")

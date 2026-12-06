#!/usr/bin/env bash
# Shared compilation options (verify-internal.sh, library-internal.sh).
# ndk-build options (NDK r21e, arm64, release), calibrated on CampaignFlgMst (29 identical functions):
# - -O2 (-Os, -Oz and -O3 deviate from it);
# - -D_FORTIFY_SOURCE=2, which the NDK enables by default since r21: without it, the copy constructor of
#   std::string is inlined, whereas the game calls it;
# - libc++ headers from sources/cxx-stl, the ones of ndk-build;
# - -std=gnu++14 at least: in gnu++11, the std::map iterator is not zeroed (CCMutableDictionary,
#   batch p1-mst); 14 and 17 cannot be told apart yet;
# - cocos2d-x without its assertions (CCMutableArray::getObjectAtIndex has none).
LIBCXX="$NDK/sources/cxx-stl"
CXXFLAGS_DEFAULT="--target=aarch64-none-linux-android21 -fpic -ffunction-sections -fdata-sections \
-funwind-tables -fstack-protector-strong -no-canonical-prefixes -fno-addrsig -O2 -D_FORTIFY_SOURCE=2 -DNDEBUG -DANDROID \
-fno-exceptions -frtti -std=gnu++14 -Wno-everything -nostdinc++ \
-isystem $LIBCXX/llvm-libc++/include -isystem $LIBCXX/llvm-libc++abi/include \
-DCCAssert(cond,msg)= -Isrc -Isrc/include \
-I/df/libs/cocos2d-x/cocos2dx -I/df/libs/cocos2d-x/cocos2dx/include -I/df/libs/cocos2d-x/cocos2dx/cocoa -I/df/libs/cocos2d-x/cocos2dx/platform \
-I/df/libs/cocos2d-x/cocos2dx/platform/android -I/df/libs/cocos2d-x/cocos2dx/kazmath/include -I/df/src/compat"

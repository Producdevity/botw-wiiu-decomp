#include "botw/teardown.h"

extern "C" void* fn_03aac5c0(void* p) { return (char*)p + 124; }

extern "C" int fn_03aac5d8(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" bool fn_03aac618(void* p) { return true; }

extern "C" bool fn_03aac620(void* p) { return true; }

extern "C" void* fn_03aac6ec(void* p) { return (char*)p + 64; }

namespace {
struct MemberPairCallTarget {
    char unknown_0[0xA58];
    char member_a58[0x1C];
    char member_a74[1];
};
} // namespace

extern "C" void fn_03a4d9d8(void*);

extern "C" int fn_03aad2b0(void*);

extern "C" void fn_03aad2f0(void* object) {
    if (fn_03aad2b0(object) != 0) {
        fn_03a4d9d8(static_cast<MemberPairCallTarget*>(object)->member_a74);
        fn_03a4d9d8(static_cast<MemberPairCallTarget*>(object)->member_a58);
    }
}

extern "C" void fn_03ab3f28(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ab3fb0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03ab41f4(void* p) { return true; }

extern "C" bool fn_03ab4228(void* p) { return true; }

extern "C" bool fn_03ab4234(void* p) { return true; }

extern "C" void fn_03ab425c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

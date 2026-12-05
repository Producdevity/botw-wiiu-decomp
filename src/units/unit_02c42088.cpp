#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"

extern "C" unsigned fn_02c401d4(void* p) { return *(unsigned*)((char*)p + 444); }

extern "C" void fn_02c4f9ac(void* object, unsigned flags);

extern "C" void fn_02c401dc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02c4f9ac, 0, 0>(object, release_flags);
}

extern "C" int fn_02c40230(void* p) { return 3; }

extern "C" void fn_02c40238(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" unsigned fn_02c40240(void* p) { return *(unsigned*)((char*)p + 20); }

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_02c4028c() { return data_10549fec; }

extern "C" void* fn_02c40298() { return data_10549fec; }

extern "C" int fn_02c402a4(void* p) { return -1; }

extern "C" unsigned char fn_02c402ac(void* p) { return *((unsigned char*)p + 24); }

extern "C" void fn_02c402b4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02c4f9ac, 0, 0>(object, release_flags);
}

extern "C" int fn_02c40308(void* p) { return 5; }

extern "C" void fn_02c40310(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" unsigned fn_02c40318(void* p) { return *(unsigned*)((char*)p + 20); }

extern "C" int fn_02c40374(void* p) { return -1; }

extern "C" bool fn_02c4037c(void* p) { return true; }

extern "C" void fn_02c40384(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02c4f9ac, 0, 0>(object, release_flags);
}

extern "C" bool fn_02c403d8(void* p) { return false; }

extern "C" void fn_02c403e0(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" unsigned fn_02c403e8(void* p) { return *(unsigned*)((char*)p + 448); }

extern "C" void* fn_02c4042c(void* p) { return (char*)p + 288; }

extern "C" void* fn_02c40434(void* p) { return (char*)p + 332; }

extern "C" void* fn_02c4043c(void* p) { return (char*)p + 20; }

extern "C" unsigned fn_02c40444(void* p) { return *(unsigned*)((char*)p + 452); }

extern "C" unsigned char fn_02c4044c(void* p) { return *((unsigned char*)p + 456); }

extern "C" void fn_02c40454(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02c4f9ac, 0, 0>(object, release_flags);
}

extern "C" bool fn_02c404a8(void* p) { return true; }

extern "C" void fn_02c404b0(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" unsigned fn_02c404b8(void* p) { return *(unsigned*)((char*)p + 476); }

extern "C" void* fn_02c404fc(void* p) { return (char*)p + 20; }

extern "C" void* fn_02c40504(void* p) { return (char*)p + 64; }

extern "C" void* fn_02c4050c(void* p) { return (char*)p + 108; }

extern "C" unsigned fn_02c40514(void* p) { return *(unsigned*)((char*)p + 480); }

extern "C" unsigned char fn_02c4051c(void* p) { return *((unsigned char*)p + 484); }

extern "C" void fn_02c40524(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02c4f9ac, 0, 0>(object, release_flags);
}

extern "C" int fn_02c40578(void* p) { return 2; }

extern "C" void fn_02c40580(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" unsigned fn_02c40588(void* p) { return *(unsigned*)((char*)p + 476); }

extern "C" void* fn_02c405cc(void* p) { return (char*)p + 20; }

extern "C" void* fn_02c405d4(void* p) { return (char*)p + 64; }

extern "C" void* fn_02c405dc(void* p) { return (char*)p + 108; }

extern "C" unsigned fn_02c405e4(void* p) { return *(unsigned*)((char*)p + 480); }

extern "C" unsigned char fn_02c405ec(void* p) { return *((unsigned char*)p + 484); }

extern "C" void fn_02c4f9ac(void*, unsigned);

extern "C" void fn_02c57924(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02c57924((char*)object + 8, 2U);
        fn_02c4f9ac(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02c405f4(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02c4205c(void* p) { return true; }

extern "C" void fn_02c4230c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02c42320(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02c423fc(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02c424d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02c425cc(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02c426a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

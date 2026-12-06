#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_030dfefc(void* object, unsigned flags);

extern "C" void fn_0394a3e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030dfefc, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1033fe40[];

extern "C" unsigned char data_1033fe50[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03099488(void*, int);

extern "C" void fn_0394afa4(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 28)) = data_1033fe40;
        (*(const void**)((char*)object + 92)) = data_1033fe50;
        fn_03099488(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_0394b0a0(void* p, unsigned v) { *(unsigned*)((char*)p + 96) = v; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104964a4, data_10496c48, data_1033fd38, Token,
                            data_1048f524, data_10492364, data_1033fd28, Token, data_10485f10,
                            data_10491608, data_1033fcf8);

extern "C" bool fn_0394b3c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" unsigned fn_0394b700(void* p) { return *(unsigned*)((char*)p + 4); }

typedef int s32;

extern "C" void fn_0394b54c(void*, void*);

extern "C" s32 data_1033ff38;

namespace {
struct Layout {
    char unknown_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void fn_0394b798(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_1033ff38;
        fn_0394b54c((char*)object + 4, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_0394d43c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned);

extern "C" void fn_0394d0e0(void*);

extern "C" s32 data_10340350;

namespace {
struct Instance {
    char unknown_0[0x18];
    s32* vtable;
};
} // namespace

extern "C" void* fn_0394d6ac(void* object) {
    void* result;

    result = object;
    if (result == 0) {
        result = fn_0308e578(0xBCU);
    }
    if (result != 0) {
        fn_0394d0e0(result);
        ((Instance*)result)->vtable = &data_10340350;
    }
    return result;
}

extern "C" void fn_0394da58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0394da9c(void* p) { return true; }

extern "C" bool fn_0394daa4(void* p) { return true; }

extern "C" void fn_0394d43c(void* object, unsigned flags);

extern "C" void fn_0394dacc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0394d43c, 0, 0>(object, release_flags);
}

extern "C" void fn_0394db20(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0394d43c, 0, 0>(object, release_flags);
}

extern "C" void fn_0394f508(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0394f51c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0394f5f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0394f6c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0394f6d8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0394f6ec(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0394f7c0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0394f894(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0394f8a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0394f8bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0394f990(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0394fa64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_0394fa78(void* p) { return *(unsigned*)((char*)p + 0); }

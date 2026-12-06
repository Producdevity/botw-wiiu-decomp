#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

typedef int s32;

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_04214ad4(void*, unsigned);

extern "C" s32 data_103206c4;

namespace {
struct Layout {
    char unknown_0[0x38];
    s32* vtable;
};
} // namespace

extern "C" void fn_037fc104(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_103206c4;
        fn_04214ad4(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" int fn_037fc1d8(void* p) { return 128; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490bec, data_10492658, data_1032063c, Pointer,
                            data_10486f8c, data_1049265c, data_1032062c, Pointer, data_104867c8,
                            data_1049160c, data_1032061c, Token, data_10485eec, data_104868ec,
                            data_1032060c, Token, data_10485ee8, data_10486a8c, data_103205fc);

extern "C" bool fn_037fc1e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_037ff9c0(void*);

extern "C" void fn_037ffab0(void*);

extern "C" void fn_037ffb7c(void*);

extern "C" void fn_037ffc50(void*);

extern "C" void fn_037ffcc0(void*, int);

extern "C" void fn_037ffce4(void*, int);

namespace {
struct FlagGateTarget {
    char unknown_0[0x41];
    unsigned char flag;
};
} // namespace

extern "C" void fn_037ffd08(void* object) {
    if (reinterpret_cast<FlagGateTarget*>(object)->flag == 0) {
        fn_037ffcc0(object, 0);
        fn_037ff9c0(object);
        fn_037ffab0(object);
        fn_037ffce4(object, 0);
        fn_037ffc50(object);
        fn_037ffb7c(object);
    }
}

extern "C" void fn_037ffec0(void* p, unsigned char v) { *((unsigned char*)p + 64) = v; }

extern "C" unsigned char fn_037ffec8(void* p) { return *((unsigned char*)p + 64); }

extern "C" void fn_034b6214(int);

extern "C" void fn_03800108(void* object) { fn_034b6214(*(int*)((char*)object + 232)); }

extern "C" void fn_038007f0(void* p, unsigned v) { *(unsigned*)((char*)p + 252) = v; }

extern "C" void fn_03801cf8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03801d0c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03801d20(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03801d34(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03801e08(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03801edc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03801f74() {}

extern "C" void fn_03801f78() {}

extern "C" void fn_03801f7c(void*, void*, int, int) {}

extern "C" unsigned data_1048657c;

extern "C" RuntimeTag data_104896f0;

extern "C" const RuntimeVTable data_103208b8;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_103208b8; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104896f0;
    if (data_1048657c == 0) {
        data_1048657c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03801f80(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" BufferedSafeString* fn_03802034(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03802108(BufferedSafeString* self, const SafeString* other) {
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

extern "C" int fn_03802298(void* p) { return 20; }

extern "C" int fn_038022a0(void* p) { return 4; }

extern "C" int fn_038023a4(void* p) { return 20; }

extern "C" int fn_038023ac(void* p) { return 4; }

extern "C" int fn_03802554(void* p) { return 20; }

extern "C" int fn_0380255c(void* p) { return 4; }

extern "C" int fn_03802704(void* p) { return 900; }

extern "C" int fn_0380270c(void* p) { return 4; }

extern "C" int fn_038028b4(void* p) { return 184; }

extern "C" int fn_038028bc(void* p) { return 4; }

extern "C" int fn_03802a64(void* p) { return 232; }

extern "C" int fn_03802a6c(void* p) { return 4; }

extern "C" int fn_03802c14(void* p) { return 40; }

extern "C" int fn_03802c1c(void* p) { return 4; }

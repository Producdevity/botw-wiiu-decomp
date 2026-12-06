#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_03580150(void* object, unsigned flags);

extern "C" void fn_035604a8(void* object, unsigned flags) {
    teardown::destroy<fn_03580150, 0, 0>(object, flags);
}

extern "C" void fn_035605b8(void* p) { *((unsigned char*)p + 26221) = 1; }

typedef unsigned char u8;

typedef int s32;

typedef float f32;

extern "C" void fn_035625a4(void*);

namespace {
struct LimitGateTarget {
    char unknown_0[0x20];
    f32 limit;
    u8 enabled;
};
} // namespace

extern "C" s32 fn_035625cc(void* object, f32 value) {
    if (static_cast<LimitGateTarget*>(object)->enabled != 0 &&
        !(value < static_cast<LimitGateTarget*>(object)->limit)) {
        return 0;
    }
    fn_035625a4(object);
    return 1;
}

extern "C" void fn_0356487c() {}

extern "C" void fn_035648bc(void* p, unsigned v) { *(unsigned*)((char*)p + 112) = v; }

extern "C" void fn_035648c4(void* p, unsigned v) { *(unsigned*)((char*)p + 116) = v; }

extern "C" void fn_03564aa4(void* object) {
    *(unsigned char*)((char*)object + 26223) = 1;
    *(unsigned char*)((char*)object + 26220) = 1;
    *(unsigned char*)((char*)object + 26225) = 1;
}

extern "C" float fn_03564e08(void* p) { return *(float*)((char*)p + 152); }

extern "C" float fn_03564e10(void* p) { return *(float*)((char*)p + 156); }

extern "C" float fn_03564e18(void* p) { return *(float*)((char*)p + 160); }

extern "C" float fn_03564e20(void* p) { return *(float*)((char*)p + 164); }

extern "C" float fn_03564f58(void* p) { return *(float*)((char*)p + 104); }

extern "C" float fn_03564f60(void* p) { return *(float*)((char*)p + 108); }

extern "C" float fn_03564f68(void* p) { return *(float*)((char*)p + 112); }

extern "C" float fn_03564f70(void* p) { return *(float*)((char*)p + 116); }

extern "C" void fn_03564fe4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03564ff8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_035650cc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_035651a0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_035651b4(void* p) { return false; }

extern "C" unsigned data_104876d4;

extern "C" RuntimeTag data_104876d0;

extern "C" const RuntimeVTable data_102e2c5c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102e2c5c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104876d0;
    if (data_104876d4 == 0) {
        data_104876d4 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_035651bc(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" const float data_102e2e34;

extern "C" float fn_03565264(void* p) { return data_102e2e34; }

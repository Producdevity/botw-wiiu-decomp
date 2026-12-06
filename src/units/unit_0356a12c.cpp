#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

typedef unsigned char u8;

typedef int s32;

typedef float f32;

extern "C" char* data_1047c390;

extern "C" f32 data_102e32b8;

extern "C" f32 data_102e3360;

namespace {
struct Player {
    char unknown_0[0x58];
    u8 locked;
    char unknown_59[0x8C - 0x59];
    f32 charge;
};

struct Manager {
    char unknown_0[0x1C];
    Player* player;
};

struct DistanceGateTarget {
    char unknown_0[0x458];
    f32 distance;
};
} // namespace

extern "C" s32 fn_03567e24(void* object) {
    Player* player = ((Manager*)data_1047c390)->player;

    if (((player != 0) && ((player->locked != 0) || !(player->charge > data_102e3360))) ||
        !(static_cast<DistanceGateTarget*>(object)->distance < data_102e32b8)) {
        return 0;
    }
    return 1;
}

extern "C" void fn_03569918(void* p) { *((unsigned char*)p + 2709) = 1; }

extern "C" void fn_0356a084(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_0356a10c(void* p) { return *(float*)((char*)p + 104); }

extern "C" float fn_0356a114(void* p) { return *(float*)((char*)p + 108); }

extern "C" float fn_0356a11c(void* p) { return *(float*)((char*)p + 112); }

extern "C" float fn_0356a124(void* p) { return *(float*)((char*)p + 116); }

extern "C" void fn_0356a1ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0356a2d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_0356a3a8(void* p) { return false; }

extern "C" unsigned data_104876d4;

extern "C" RuntimeTag data_104876d0;

extern "C" const RuntimeVTable data_102e303c;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102e303c; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104876d0;
    if (data_104876d4 == 0) {
        data_104876d4 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0356a458(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" const float data_102e32c4;

extern "C" float fn_0356a500(void* p) { return data_102e32c4; }

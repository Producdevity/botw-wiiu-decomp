#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"

extern "C" const float data_103c8d5c;

extern "C" float fn_03bb28b4(void* p) { return data_103c8d5c; }

extern "C" void fn_03bb4720(void* p) { *(int*)((char*)p + 0) = 0; }

extern "C" unsigned data_104940b4;

extern "C" RuntimeTag data_104953e8;

extern "C" const RuntimeVTable data_103c8e94;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_103c8e94; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104953e8;
    if (data_104940b4 == 0) {
        data_104940b4 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03bb4a40(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

typedef int s32;

namespace {
struct Pair {
    s32* vtable;
    s32 first;
    s32 second;
};
} // namespace

extern "C" void* fn_0308e578(unsigned);

extern "C" s32 data_103cba3c;

extern "C" void fn_03bb5058(void* self, s32 first, s32 second) {
    Pair* object = (Pair*)self;
    if (object != 0 || (object = (Pair*)fn_0308e578(0xCU), object != 0)) {
        object->second = second;
        object->first = first;
        object->vtable = &data_103cba3c;
    }
}

extern "C" void fn_03bb54e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03bb54f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

typedef float f32;

extern "C" float fn_042108d8(float);

extern "C" f32 data_103cba90;

extern "C" f32 data_103cba9c;

extern "C" f32 data_103cbaa0;

extern "C" f32 fn_03bb5544(f32 farg0) {
    if ((data_103cba90 > farg0) || !(farg0 > data_103cba90)) {
        return data_103cba9c;
    }
    return data_103cbaa0 * fn_042108d8(farg0);
}

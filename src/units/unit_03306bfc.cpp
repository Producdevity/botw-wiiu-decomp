#include "botw/runtime_type_chain.h"

extern "C" bool fn_03305b28(void* p) { return true; }

extern "C" bool fn_03305b34(void* p) { return true; }

typedef int s32;

typedef float f32;

extern "C" f32 data_102ad778;

extern "C" f32 data_102ad7b4;

namespace {
struct VtableQueryTarget {
    char unknown_0[0xFC];
    void* const* vtable;
};
} // namespace

extern "C" f32 fn_03306234(void* object) {
    if (reinterpret_cast<s32 (*)()>(static_cast<VtableQueryTarget*>(object)->vtable[83])() == 0) {
        return data_102ad7b4;
    }
    return data_102ad778;
}

extern "C" void fn_0330844c(void*, void*);

extern "C" void fn_03306290(void* object, void** target) {
    void* const* vtable = *(void* const**)target;
    ((s32 (*)(void**))vtable[9])(target);
    fn_0330844c(object, target);
}

extern "C" void fn_03317400(void*, void*);

extern "C" int fn_03317670(void*, void*);

extern "C" void* data_1046d780;

namespace {
struct Owner {
    unsigned char unknown_0[4];
    void* key;
    unsigned char unknown_8[0xFC];
    s32 state;
};
} // namespace

extern "C" void fn_03306390(void* owner) {
    void* manager;

    if (((Owner*)owner)->state == 1) {
        manager = data_1046d780;
        if ((manager != 0) && (fn_03317670(manager, ((Owner*)owner)->key) != 0)) {
            fn_03317400(manager, 0);
        }
    }
}

extern "C" void fn_03306bf0(void* object, float x, float y) {
    *(float*)((char*)object + 504) = x;
    *(float*)((char*)object + 508) = y;
}

extern "C" bool fn_03306cc0(void* p) { return true; }

extern "C" void* fn_03306cc8(void* p) { return (char*)p + 1260; }

extern "C" void* fn_03306cd0(void* p) { return (char*)p + 1284; }

extern "C" void* fn_03306cd8(void* p) { return (char*)p + 1308; }

extern "C" void* fn_03306ce0(void* p) { return (char*)p + 1332; }

extern "C" void* fn_03306ce8(void* p) { return (char*)p + 1356; }

extern "C" void* fn_03306cf0(void* p) { return (char*)p + 1380; }

extern "C" void* fn_03306cf8(void* p) { return (char*)p + 1404; }

extern "C" void* fn_03306d00(void* p) { return (char*)p + 1428; }

extern "C" void fn_03306d20(void* p, float v) { *(float*)((char*)p + 444) = v; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486ab4, data_10492e20, data_102ad764, Token,
                            data_104868d0, data_104868cc, data_102ad754, Token, data_104862fc,
                            data_104868c8, data_102ad744);

extern "C" bool fn_03306d5c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03306e18(void* p, unsigned v) { *(unsigned*)((char*)p + 496) = v; }

extern "C" unsigned fn_03306e20(void* p) { return *(unsigned*)((char*)p + 496); }

extern "C" void fn_03306e28(void* p, float v) { *(float*)((char*)p + 512) = v; }

extern "C" float fn_03306e30(void* p) { return *(float*)((char*)p + 512); }

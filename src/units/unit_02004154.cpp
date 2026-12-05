#include "botw/runtime_type_chain.h"

extern "C" int fn_02b74860(void*, int);

extern "C" void fn_034c44a4(void*, int);

extern "C" bool fn_0378da88(void*);

namespace {
struct Actor {
    char padding_0[0x3A0];
    void* target;
    char padding_3A4[0x844 - 0x3A4];
    char slots[1];
};
} // namespace

extern "C" void fn_02003088(void* object) {
    Actor* actor = (Actor*)object;
    void* target = actor->target;
    if (target != 0) {
        if (fn_0378da88(actor->slots) != 0) {
            fn_034c44a4(target, fn_02b74860(actor->slots, 0));
            fn_034c44a4(target, fn_02b74860(actor->slots, 1));
            return;
        }
        fn_034c44a4(target, 0);
    }
}

extern "C" bool fn_020041c8(void*) { return true; }

extern "C" bool fn_02004204(void*) { return false; }

extern "C" const float data_10001260;

extern "C" float fn_02004210(void* p) { return data_10001260; }

extern "C" bool fn_0200421c(void*) { return false; }

extern "C" bool fn_02004224(void*) { return false; }

extern "C" bool fn_02004234(void*) { return false; }

extern "C" void fn_02004354(void* object) {
    *(int*)object = 0;
    *(unsigned char*)((char*)object + 4) = 0;
}

extern "C" int fn_02004364(void*) { return -1; }

extern "C" bool fn_0200436c(void*) { return false; }

extern "C" bool fn_02004374(void*) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10486468, data_1048646c, data_100011e0, Pointer,
                            data_10485ce0, data_10485ce4, data_100011d0, Pointer, data_10485cd8,
                            data_10485cdc, data_100011c0, Pointer, data_10485cd0, data_10485cd4,
                            data_100011b0);

extern "C" bool fn_02004404(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
